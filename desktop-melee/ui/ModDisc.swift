// SPDX-License-Identifier: GPL-3.0-or-later
// The optional mod disc (docs/desktop-melee/akaneia-fighters.md, F1): the Match tab's Mod disc
// control. A chosen file passes the same strict check as DESKTOP_MELEE_MOD_DISC
// (desktop-melee/src/disc_check.cpp: exactly a supported release, by size and SHA-1), hashed
// on a background thread. Only a file that passed is saved (modDisc.path), and the pass is
// remembered in the game's own record (path, size and modification time), so the game opens
// it at launch without hashing again. The game opens its discs only at launch: a change
// applies the next time Desktop Melee starts.
import AppKit
import DesktopMeleeBridge
import SwiftUI
import UniformTypeIdentifiers

final class ModDiscSettings: ObservableObject {
    static let shared = ModDiscSettings()
    private static var defaults: UserDefaults { Settings.defaults }
    private static let pathKey = "modDisc.path"

    /// The saved choice, nil when Off. With no choice saved yet, a disc in the mod-discs
    /// folder is on by default (ACE first), so the mods play without a trip to the Match tab;
    /// Off is saved as an empty path so it sticks.
    static var savedPath: String? {
        guard let path = defaults.string(forKey: pathKey) else { return defaultPath }
        return path.isEmpty ? nil : path
    }

    private static var defaultPath: String? {
        guard let folder,
              let names = try? FileManager.default.contentsOfDirectory(atPath: folder.path)
        else { return nil }
        let discs = names.filter {
            ["iso", "gcm", "ciso", "rvz"].contains(($0 as NSString).pathExtension.lowercased())
        }.sorted()
        let pick = discs.first { $0.lowercased().hasPrefix("ace") } ?? discs.first
        return pick.map { folder.appendingPathComponent($0).path }
    }

    /// DESKTOP_MELEE_MOD_DISC is set: it decides the mod disc, and the control is locked.
    static let locked = ProcessInfo.processInfo.environment["DESKTOP_MELEE_MOD_DISC"] != nil

    /// Where mod discs live by convention; the file chooser opens there.
    static var folder: URL? {
        FileManager.default.urls(for: .applicationSupportDirectory, in: .userDomainMask).first?
            .appendingPathComponent("Desktop Melee/mod-discs", isDirectory: true)
    }

    enum Activity: Equatable {
        case none
        case checking(file: String, percent: Int)
        case refused(file: String, reason: String)
    }

    /// The saved file and the release it passed as; both nil when Off.
    @Published private(set) var path: String?
    @Published private(set) var release: String?
    @Published private(set) var activity = Activity.none
    /// The release the running game reads, nil on the 1.02 disc.
    @Published private(set) var running: String?

    private var check: OpaquePointer?
    private var checking: String?
    private var timer: Timer?
    private let live: Bool

    private init() {
        live = true
        path = Self.savedPath
    }

    /// DESKTOP_MELEE_DUMP: a fixed state, neither saved nor checked.
    init(preview release: String?, path: String?, activity: Activity, running: String?) {
        live = false
        self.path = path
        self.release = release
        self.activity = activity
        self.running = running
    }

    /// From the Match tab while it shows. The saved file's release comes from the game's
    /// record, which its launch has updated by then; a file moved or changed since is checked
    /// again here.
    func refresh() {
        guard live else { return }
        let now = desktop_melee_mod_disc().map { String(cString: $0) }
        if running != now { running = now }
        guard !Self.locked, let path, release == nil, activity == .none else { return }
        if let remembered = desktop_melee_mod_disc_remembered(path) {
            release = String(cString: remembered)
        } else {
            startCheck(path)
        }
    }

    func choose() {
        let panel = NSOpenPanel()
        panel.message = "Choose a mod's disc image: Akaneia 1.0.1 or ACE 2.0.1"
        panel.prompt = "Choose"
        panel.canChooseFiles = true
        panel.canChooseDirectories = false
        panel.allowsMultipleSelection = false
        panel.allowedContentTypes = ["iso", "gcm", "ciso", "rvz"].compactMap {
            UTType(filenameExtension: $0)
        }
        if let folder = Self.folder, FileManager.default.fileExists(atPath: folder.path) {
            panel.directoryURL = folder
        }
        // Above the game overlay, which sits just under the menu bar.
        panel.level = .popUpMenu
        NSApp.activate(ignoringOtherApps: true)
        panel.begin { [weak self] response in
            if response == .OK, let url = panel.url { self?.startCheck(url.path) }
        }
    }

    func turnOff() {
        stopCheck()
        save(nil, release: nil)
        activity = .none
    }

    private func save(_ path: String?, release: String?) {
        Self.defaults.set(path ?? "", forKey: Self.pathKey)
        self.path = path
        self.release = release
    }

    private func startCheck(_ file: String) {
        guard live else { return }
        stopCheck()
        activity = .checking(file: file, percent: 0)
        checking = file
        check = desktop_melee_mod_disc_check_start(file)
        let timer = Timer(timeInterval: 0.1, repeats: true) { [weak self] _ in self?.poll() }
        // .common: the check keeps going while a menu or the file chooser tracks events.
        RunLoop.main.add(timer, forMode: .common)
        self.timer = timer
    }

    private func poll() {
        guard let check, let file = checking else { return }
        var message = [CChar](repeating: 0, count: 512)
        var percent: Int32 = 0
        let state = desktop_melee_disc_check_poll(check, &percent, &message, Int32(message.count))
        if state == DESKTOP_MELEE_DISC_CHECKING {
            activity = .checking(file: file, percent: Int(percent))
            return
        }
        stopCheck()
        let text = String(cString: message)
        if state == DESKTOP_MELEE_DISC_VERIFIED, let name = desktop_melee_mod_disc_release(text) {
            let release = String(cString: name)
            NSLog("desktop-melee: mod disc %@ (checked: %@)", file, release)
            desktop_melee_mod_disc_remember(file, text)
            save(file, release: release)
            activity = .none
            return
        }
        NSLog("desktop-melee: mod disc %@ (refused: %@)", file, text)
        // The setting only ever holds a file that passed.
        if file == path { save(nil, release: nil) }
        activity = .refused(file: file, reason: FileManager.default.fileExists(atPath: file)
                            ? Self.reason(state) : "This file is missing or was moved.")
    }

    /// Why a check refused a file, for the player.
    static func reason(_ state: DesktopMeleeDiscState) -> String {
        switch state {
        case DESKTOP_MELEE_DISC_REJECTED:
            return "This file isn't a Melee USA disc image."
        case DESKTOP_MELEE_DISC_MODIFIED:
            return "This disc isn't Akaneia 1.0.1 or ACE 2.0.1, or it is a modified or bad copy."
        default:
            return "This file could not be read."
        }
    }

    private func stopCheck() {
        timer?.invalidate()
        timer = nil
        checking = nil
        if let check {
            desktop_melee_disc_check_free(check)
            self.check = nil
        }
    }
}

private var chosenModDisc: UnsafeMutablePointer<CChar>?

/// Called from C (desktop_melee_mod_disc_open) once the 1.02 disc is open: the saved mod
/// disc, or nil for Off. The game checks it again before reading it.
@_cdecl("desktop_melee_ui_mod_disc")
public func desktopMeleeUIModDisc() -> UnsafePointer<CChar>? {
    guard let path = ModDiscSettings.savedPath else { return nil }
    free(chosenModDisc)
    chosenModDisc = strdup(path)
    return UnsafePointer(chosenModDisc)
}

// MARK: - The Match tab's section

struct ModDiscSection: View {
    @ObservedObject var modDisc: ModDiscSettings

    private var value: String {
        if ModDiscSettings.locked { return modDisc.running ?? "Off" }
        if let release = modDisc.release { return release }
        return modDisc.path != nil ? "Checking" : "Off"
    }

    var body: some View {
        Section(title: "Mod disc") {
            HStack(spacing: 10) {
                OptionLabel(symbol: "opticaldisc", text: "Mod disc")
                Spacer()
                MText(value, size: 19)
                    .foregroundStyle(.secondary)
            }
            if ModDiscSettings.locked {
                note("Set by DESKTOP_MELEE_MOD_DISC in the environment.")
            } else {
                HStack(spacing: 8) {
                    PanelButton(symbol: "folder", text: "Choose...") {
                        MenuSound.confirm.play()
                        modDisc.choose()
                    }
                    PanelButton(symbol: "xmark", text: "Off") {
                        MenuSound.back.play()
                        modDisc.turnOff()
                    }
                    .disabled(modDisc.path == nil && modDisc.activity == .none)
                }
                status
                if case .checking = modDisc.activity {
                    EmptyView()
                } else if modDisc.release != modDisc.running {
                    note(modDisc.release.map {
                        "\($0) plays the next time Desktop Melee starts: quit and open it again."
                    } ?? "The 1.02 disc plays the next time Desktop Melee starts: quit and "
                        + "open it again.")
                } else if case .none = modDisc.activity {
                    note(modDisc.running.map {
                        "Playing \($0): its fighters are in the Players tab."
                    } ?? "Akaneia 1.0.1 and ACE 2.0.1 add fighters. Choose the mod's disc image, "
                        + "built from your 1.02 disc with the mod's own patch.")
                }
            }
        }
    }

    @ViewBuilder
    private var status: some View {
        switch modDisc.activity {
        case .none:
            if let path = modDisc.path, let release = modDisc.release {
                row(title: "\(release) · verified", detail: fileName(path)) {
                    Image(systemName: "checkmark.circle.fill").foregroundStyle(.green)
                }
            }
        case .checking(let file, let percent):
            VStack(alignment: .leading, spacing: 6) {
                row(title: "Checking the disc... \(percent)%", detail: fileName(file)) {
                    Image(systemName: "opticaldisc").foregroundStyle(.secondary)
                }
                ProgressBar(fraction: Double(percent) / 100)
            }
        case .refused(let file, let reason):
            row(title: reason, detail: fileName(file)) {
                Image(systemName: "xmark.octagon.fill").foregroundStyle(.red)
            }
        }
    }

    private func note(_ text: String) -> some View {
        MParagraph(text, size: 15, width: 300)
            .foregroundStyle(.secondary)
            .frame(maxWidth: .infinity, alignment: .leading)
    }

    private func fileName(_ path: String) -> String { (path as NSString).lastPathComponent }

    private func row<Icon: View>(title: String, detail: String,
                                 @ViewBuilder icon: () -> Icon) -> some View {
        HStack(alignment: .top, spacing: 10) {
            icon()
                .font(.system(size: 15))
                .frame(width: 18, height: 18)
            VStack(alignment: .leading, spacing: 2) {
                MParagraph(title, size: 17, width: 272)
                MText(detail, size: 15)
                    .foregroundStyle(.secondary)
                    .frame(maxWidth: 272, alignment: .leading)
                    .clipped()
            }
        }
        .frame(maxWidth: .infinity, alignment: .leading)
    }
}

/// A rounded button like Pause and hide's.
private struct PanelButton: View {
    let symbol: String
    let text: String
    let action: () -> Void
    @Environment(\.isEnabled) private var isEnabled

    var body: some View {
        Button(action: action) {
            HStack(spacing: 6) {
                Image(systemName: symbol)
                MText(text, size: 18)
            }
            .frame(maxWidth: .infinity)
            .padding(.vertical, 6)
            .background(
                RoundedRectangle(cornerRadius: 10, style: .continuous)
                    .fill(Color.primary.opacity(isEnabled ? 0.1 : 0.04))
            )
            .foregroundStyle(isEnabled ? Color.primary : Color.secondary.opacity(0.5))
        }
        .buttonStyle(.plain)
    }
}
