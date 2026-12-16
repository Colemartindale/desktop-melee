// SPDX-License-Identifier: GPL-3.0-or-later
// The Players tab: character, costume and Human/CPU for P1 and P2, picked
// from Melee's own select grid.
import DesktopMeleeBridge
import SwiftUI

// MARK: - Roster

/// A character in the grid. Melee's select screen has no Sheik tile (Zelda
/// turns into Sheik), so Sheik borrows Zelda's icon and portraits.
struct Fighter: Identifiable {
    let ckind: Int
    let name: String
    /// The select grid entry whose face icon this tile shows.
    let rosterIndex: Int
    var id: Int { ckind }
    var isSheik: Bool { ckind == Roster.sheik }
}

enum Roster {
    static let zelda = 0x12
    static let sheik = 0x13
    /// Character kinds 0x00...0x19 are playable.
    static let playable = 0..<0x1A
    /// The character kinds of the fighters a mod disc adds (after ChKind_None, 0x21). Which of
    /// them exist depends on the disc: only the roster says.
    static let added = 0x22..<0x4A
    static let fox = 0x02
    static let bowser = 0x05

    static let names: [Int: String] = [
        0x00: "Captain Falcon", 0x01: "Donkey Kong", 0x02: "Fox", 0x03: "Mr. Game & Watch",
        0x04: "Kirby", 0x05: "Bowser", 0x06: "Link", 0x07: "Luigi", 0x08: "Mario",
        0x09: "Marth", 0x0A: "Mewtwo", 0x0B: "Ness", 0x0C: "Peach", 0x0D: "Pikachu",
        0x0E: "Ice Climbers", 0x0F: "Jigglypuff", 0x10: "Samus", 0x11: "Yoshi",
        0x12: "Zelda", 0x13: "Sheik", 0x14: "Falco", 0x15: "Young Link",
        0x16: "Dr. Mario", 0x17: "Roy", 0x18: "Pichu", 0x19: "Ganondorf",
    ]

    /// The grid in Melee's order (rows of 9, 9 and 7), Sheik closing the last
    /// row, then the fighters a mod disc adds, nine to a row. Empty until the
    /// game has loaded the roster.
    static func rows() -> [[Fighter]] {
        var all: [Fighter] = []
        var added: [Fighter] = []
        var zeldaIndex: Int?
        for i in 0..<Int(desktop_melee_roster_count()) {
            var ckind: Int32 = 0, costumes: Int32 = 0
            guard desktop_melee_roster_entry(Int32(i), &ckind, &costumes) else { continue }
            let ck = Int(ckind)
            if let name = addedName(i) {
                added.append(Fighter(ckind: ck, name: name, rosterIndex: i))
                continue
            }
            all.append(Fighter(ckind: ck, name: names[ck] ?? "?", rosterIndex: i))
            if ck == zelda { zeldaIndex = i }
        }
        if let z = zeldaIndex {
            all.append(Fighter(ckind: sheik, name: "Sheik", rosterIndex: z))
        }
        guard all.count > 18 else { return all.isEmpty ? [] : [all] }
        var rows = [Array(all[0..<9]), Array(all[9..<18]), Array(all[18...])]
        for start in stride(from: 0, to: added.count, by: 9) {
            rows.append(Array(added[start..<min(start + 9, added.count)]))
        }
        return rows
    }

    /// The name of roster entry `index` when a mod disc added it (nil for
    /// Melee's own characters).
    private static func addedName(_ index: Int) -> String? {
        desktop_melee_roster_name(Int32(index)).map { String(cString: $0) }
    }

    /// The character's name: Melee's, or the mod disc's for an added fighter.
    static func name(_ ckind: Int) -> String {
        if let name = names[ckind] { return name }
        return rosterIndex(ckind).flatMap(addedName) ?? "?"
    }

    /// The added fighter the open disc calls `name`, if it is on the roster.
    static func added(named name: String) -> Int? {
        for i in 0..<Int(desktop_melee_roster_count()) {
            var ck: Int32 = 0, n: Int32 = 0
            if desktop_melee_roster_entry(Int32(i), &ck, &n), addedName(i) == name { return Int(ck) }
        }
        return nil
    }

    /// How many costumes `ckind` has, or nil before the roster is loaded.
    static func costumes(_ ckind: Int) -> Int? {
        let n = Int(desktop_melee_costume_count(Int32(ckind)))
        return n > 0 ? n : nil
    }

    /// The select screen portrait. Sheik shows Zelda's, as Melee's does.
    static func portrait(ckind: Int, costume: Int) -> CGImage? {
        GameImages.portrait(ckind: ckind == sheik ? zelda : ckind, costume: costume)
    }

    /// The select grid entry for `ckind` (its announcer callout); none for Sheik.
    static func rosterIndex(_ ckind: Int) -> Int? {
        guard ckind != sheik else { return nil }
        for i in 0..<Int(desktop_melee_roster_count()) {
            var ck: Int32 = 0, n: Int32 = 0
            if desktop_melee_roster_entry(Int32(i), &ck, &n), Int(ck) == ckind { return i }
        }
        return nil
    }
}

enum PlayerColor {
    static let p1 = Color(red: 0.91, green: 0.23, blue: 0.22)
    static let p2 = Color(red: 0.24, green: 0.46, blue: 0.96)

    static func of(_ player: Int) -> Color { player == 0 ? p1 : p2 }
}

// MARK: - Settings

/// P1 and P2's picks, remembered across launches and handed to the game's
/// GM_DESKTOP_MELEE mode whenever they change. The rules part of the setup is left as
/// the game has it (the Match tab owns it).
final class PlayerSettings: ObservableObject {
    struct Player: Equatable {
        var ckind: Int
        var costume: Int
        var cpu: Bool
        var level: Int
        /// An added fighter's name, which finds it again on another mod disc
        /// (its character kind depends on the disc).
        var added: String?
    }

    private static var defaults: UserDefaults { Settings.defaults }

    @Published private(set) var players: [Player]
    /// The player the grid picks for.
    @Published var editing = 0

    init() {
        var setup = DesktopMeleeMatchSetup()
        desktop_melee_match_setup(&setup)
        let game = [setup.players.0, setup.players.1]
        let d = Self.defaults
        players = (0..<2).map { i in
            let key = "players.p\(i + 1)."
            let g = game[i]
            var ckind = d.object(forKey: key + "ckind") as? Int ?? Int(g.ckind)
            // An added fighter is checked against the disc once the roster is loaded (validate).
            if !Roster.playable.contains(ckind) && !Roster.added.contains(ckind) { ckind = Int(g.ckind) }
            return Player(ckind: ckind,
                          costume: max(0, d.object(forKey: key + "costume") as? Int ?? Int(g.costume)),
                          cpu: d.object(forKey: key + "cpu") as? Bool ?? (g.cpu != 0),
                          level: max(1, min(9, d.object(forKey: key + "level") as? Int ?? Int(g.cpu_level))),
                          added: Roster.added.contains(ckind) ? d.string(forKey: key + "added") : nil)
        }
        push()
    }

    /// The grid picks `fighter` for the player being edited.
    func pick(_ fighter: Fighter) {
        let i = editing
        players[i].ckind = fighter.ckind
        players[i].added = Roster.added.contains(fighter.ckind) ? fighter.name : nil
        commit()
        MenuSound.confirm.play()
        if let index = Roster.rosterIndex(fighter.ckind) {
            MenuSound.announce(rosterIndex: index)
        }
    }

    func setCostume(_ player: Int, _ costume: Int) {
        guard !costumeTaken(player, costume) else {
            MenuSound.denied.play()
            return
        }
        players[player].costume = costume
        commit()
        MenuSound.confirm.play()
    }

    func setCPU(_ player: Int, _ cpu: Bool) {
        guard players[player].cpu != cpu else { return }
        players[player].cpu = cpu
        commit()
        MenuSound.confirm.play()
    }

    func setLevel(_ player: Int, _ level: Int) {
        let level = max(1, min(9, level))
        guard players[player].level != level else { return }
        players[player].level = level
        commit()
        MenuSound.move.play()
    }

    /// The other player already wears this costume of the same character.
    func costumeTaken(_ player: Int, _ costume: Int) -> Bool {
        let other = players[1 - player]
        return other.ckind == players[player].ckind && other.costume == costume
    }

    /// DESKTOP_MELEE_DUMP: `fighter` in `costume` for `player`, in a copy of
    /// the settings that is neither saved nor sent to the game.
    func preview(_ player: Int, _ fighter: Fighter, costume: Int, cpu: Bool) -> PlayerSettings {
        let copy = PlayerSettings()
        copy.players = players
        copy.players[player] = Player(ckind: fighter.ckind, costume: costume, cpu: cpu,
                                      level: players[player].level, added: fighter.name)
        copy.editing = player
        return copy
    }

    /// Re-checks costumes once the roster is loaded (counts are known then),
    /// and an added fighter against the open disc: found again by name, or
    /// Fox when the disc does not have it.
    func validate() {
        let before = players
        for i in 0..<2 where GameAssets.shared.ready && Roster.added.contains(players[i].ckind) {
            if let ckind = players[i].added.flatMap(Roster.added(named:)) {
                players[i].ckind = ckind
            } else {
                players[i].ckind = Roster.fox
                players[i].added = nil
            }
        }
        normalize()
        if players != before { commit() }
    }

    /// Costumes in range for each character, and two players on the same
    /// character in different costumes (Melee's select screen moves the
    /// later one to the next free costume). The edited player gives way.
    private func normalize() {
        for i in 0..<2 {
            if let n = Roster.costumes(players[i].ckind), players[i].costume >= n {
                players[i].costume = 0
            }
        }
        let mover = editing
        if costumeTaken(mover, players[mover].costume) {
            let n = Roster.costumes(players[mover].ckind) ?? players[mover].costume + 2
            for step in 1..<max(2, n) {
                let c = (players[mover].costume + step) % max(1, n)
                if !costumeTaken(mover, c) {
                    players[mover].costume = c
                    break
                }
            }
        }
    }

    private func commit() {
        normalize()
        let d = Self.defaults
        for (i, p) in players.enumerated() {
            let key = "players.p\(i + 1)."
            d.set(p.ckind, forKey: key + "ckind")
            d.set(p.costume, forKey: key + "costume")
            d.set(p.cpu, forKey: key + "cpu")
            d.set(p.level, forKey: key + "level")
            d.set(p.added, forKey: key + "added")
        }
        push()
    }

    private func push() {
        var setup = DesktopMeleeMatchSetup()
        desktop_melee_match_setup(&setup)
        // Only this tab's fields: the port belongs to the Controls tab.
        func apply(_ p: Player, to g: inout DesktopMeleePlayerSetup) {
            g.ckind = Int32(p.ckind)
            g.costume = Int32(p.costume)
            g.cpu = p.cpu ? 1 : 0
            g.cpu_level = Int32(p.level)
        }
        apply(players[0], to: &setup.players.0)
        apply(players[1], to: &setup.players.1)
        desktop_melee_set_match_setup(&setup)
    }
}

// MARK: - Tab

struct PlayersTab: View {
    @ObservedObject var players: PlayerSettings
    @ObservedObject var match: MatchSettings
    @ObservedObject private var assets = GameAssets.shared
    private let poll = Timer.publish(every: 0.5, on: .main, in: .common).autoconnect()

    var body: some View {
        VStack(alignment: .leading, spacing: 12) {
            HStack(alignment: .top, spacing: 10) {
                PlayerCard(index: 0, players: players)
                PlayerCard(index: 1, players: players)
            }
            CharacterGrid(players: players)
            MParagraph(match.active
                       ? "Changes apply at the next match. Restart applies them now."
                       : "Changes apply when the match starts.",
                       size: 15, width: 330)
                .foregroundStyle(.secondary)
        }
        .onAppear {
            players.validate()
            match.refresh()
        }
        .onChange(of: assets.ready) { _ in players.validate() }
        .onReceive(poll) { _ in match.refresh() }
    }
}

// MARK: - Player card

private extension Color {
    init(cardRGB rgb: Int) {
        self.init(red: Double(rgb >> 16) / 255, green: Double((rgb >> 8) & 255) / 255,
                  blue: Double(rgb & 255) / 255)
    }
}

private struct CardFrame: Shape {
    func path(in rect: CGRect) -> Path {
        let w = rect.width, h = rect.height
        var path = Path()
        path.addLines([CGPoint(x: 7, y: 0), CGPoint(x: w - 7, y: 0),
                       CGPoint(x: w, y: 7), CGPoint(x: w, y: h - 7),
                       CGPoint(x: w - 7, y: h), CGPoint(x: 7, y: h),
                       CGPoint(x: 0, y: h - 7), CGPoint(x: 0, y: 7)])
        path.closeSubpath()
        return path
    }
}

struct PlayerCard: View {
    let index: Int
    @ObservedObject var players: PlayerSettings
    @ObservedObject private var assets = GameAssets.shared

    private var player: PlayerSettings.Player { players.players[index] }
    private var editing: Bool { players.editing == index }
    private var light: Color { Color(cardRGB: index == 0 ? 0xff6556 : 0x639ffa) }
    private var mid: Color { Color(cardRGB: index == 0 ? 0xca1922 : 0x1747c2) }
    private var dark: Color { Color(cardRGB: index == 0 ? 0x58040c : 0x09154d) }
    private let base = Color(cardRGB: 0x101018)
    private let gold = Color(cardRGB: 0xffd924)

    private var rim: LinearGradient {
        let colors = editing ? [0xfffede, 0xffcf00, 0xfff882, 0xffa600, 0xfff38a]
                             : [0xffffff, 0x828492, 0xdedfeb, 0x53545a]
        return LinearGradient(colors: colors.map(Color.init(cardRGB:)),
                              startPoint: .topLeading, endPoint: .bottomTrailing)
    }

    var body: some View {
        VStack(spacing: 0) {
            header
                .padding(.bottom, 2)
            portrait
            costumes
            levelRow
                .opacity(player.cpu ? 1 : 0.45)
                .disabled(!player.cpu)
        }
        .frame(width: 155)
        .padding(.bottom, 2)
        .padding(2)
        .background(LinearGradient(stops: [.init(color: base, location: 0.7),
                                           .init(color: Color(cardRGB: 0x292934), location: 1)],
                                   startPoint: .top, endPoint: .bottom))
        .clipShape(CardFrame())
        .padding(2)
        .background(CardFrame().fill(rim))
        .foregroundStyle(.white)
        .environment(\.colorScheme, .dark)
        .contentShape(Rectangle())
        .onTapGesture { select() }
    }

    private func select() {
        guard !editing else { return }
        players.editing = index
        MenuSound.move.play()
    }

    private var header: some View {
        HStack(spacing: 4) {
            let label = "P\(index + 1)"
            Group {
                if let image = GameImages.cssArt(index == 0 ? DESKTOP_MELEE_CSS_P1 : DESKTOP_MELEE_CSS_P2) {
                    Image(image, scale: 1, label: Text(label))
                        .resizable()
                        .blendMode(.screen)
                } else {
                    Text(label).font(.system(size: 15, weight: .heavy))
                }
            }
            .frame(width: 37, height: 13)
            HStack(spacing: 0) {
                mode("Human", art: DESKTOP_MELEE_CSS_HMN, cpu: false)
                mode("CPU", art: DESKTOP_MELEE_CSS_CPU, cpu: true)
            }
            .padding(2)
            .background(base)
            .shadow(color: .white.opacity(0.4), radius: 0, y: 1)
            .transformEffect(CGAffineTransform(a: 1, b: 0, c: -0.16, d: 1, tx: 2, ty: 0))
        }
        .frame(maxWidth: .infinity)
        .frame(height: 31)
        .background(LinearGradient(colors: [light, mid, dark], startPoint: .top, endPoint: .bottom))
        .clipShape(CardFrame())
        .compositingGroup()
    }

    private func mode(_ title: String, art: Int, cpu: Bool) -> some View {
        let selected = player.cpu == cpu
        return Button {
            players.editing = index
            players.setCPU(index, cpu)
        } label: {
            Group {
                if let image = GameImages.cssArt(art) {
                    Image(decorative: image, scale: 1).resizable().scaledToFit()
                } else {
                    Text(title).font(.system(size: 12, weight: .heavy))
                }
            }
            .frame(width: 46, height: 18)
            .opacity(selected ? 1 : 0.45)
            .frame(width: 51, height: 21)
            .background {
                if selected {
                    LinearGradient(colors: [light, dark], startPoint: .top, endPoint: .bottom)
                }
            }
            .contentShape(Rectangle())
        }
        .buttonStyle(.plain)
        .accessibilityLabel(title)
        .accessibilityAddTraits(selected ? .isSelected : [])
    }

    private var portrait: some View {
        let inset = RoundedRectangle(cornerRadius: 16)
        return PlayerColor.of(index)
            .frame(height: 203)
            .overlay {
                inset.fill(dark.opacity(0.24))
                    .overlay(inset.strokeBorder(dark.opacity(0.65), lineWidth: 2))
                    .padding(6)
            }
            .overlay {
                if let image = Roster.portrait(ckind: player.ckind, costume: player.costume) {
                    GeometryReader { window in
                        let width = window.size.width
                        let aspect = CGFloat(image.height) / CGFloat(image.width)
                        Image(decorative: image, scale: 1)
                            .resizable()
                            .interpolation(.high)
                            .frame(width: width, height: width * aspect)
                    }
                    .clipped()
                } else {
                    Image(systemName: "person.fill")
                        .font(.system(size: 36))
                        .foregroundStyle(.white.opacity(0.6))
                }
            }
            .overlay(alignment: .bottom) { nameStrip.padding(.bottom, 3) }
            .overlay(alignment: .bottomLeading) {
                if editing {
                    Group {
                        if let hand = GameImages.cssArt(DESKTOP_MELEE_CSS_HAND) {
                            Image(decorative: hand, scale: 1).resizable()
                        } else {
                            Image(systemName: "hand.point.up.left.fill").font(.system(size: 16))
                        }
                    }
                    .frame(width: 21, height: 28)
                    .padding(6)
                    .padding(.bottom, player.ckind == Roster.bowser ? 69 : 31)
                    .accessibilityLabel("Editing")
                }
            }
    }

    private var nameStrip: some View {
        let name = Roster.name(player.ckind)
        return MText(name, size: fittedSize(name, size: 22, width: 128))
            .lineLimit(1)
            .foregroundStyle(.white)
            .padding(.horizontal, 4)
            .frame(minWidth: 110)
            .frame(height: 22)
            .background(Color.black)
            .padding(3)
            .background(LinearGradient(colors: [Color(white: 0.95), Color(white: 0.55),
                                                Color(white: 0.8)],
                                       startPoint: .top, endPoint: .bottom))
            .overlay(Rectangle().strokeBorder(base, lineWidth: 1))
    }

    private var costumes: some View {
        let count = Roster.costumes(player.ckind) ?? 1
        let spacing: CGFloat = count > 4 ? 3 : 5
        let width = min(30, (149 - spacing * CGFloat(count - 1)) / CGFloat(count))
        return HStack(spacing: spacing) {
            ForEach(0..<count, id: \.self) { c in
                costume(c, width: width, narrow: count > 6)
            }
        }
        .frame(height: 49)
    }

    // Weak keys let the measurements expire with the disc image cache.
    private static let portraitInsets = NSMapTable<CGImage, NSNumber>.weakToStrongObjects()

    private func leftInset(_ image: CGImage) -> CGFloat {
        if let cached = Self.portraitInsets.object(forKey: image) {
            return CGFloat(cached.doubleValue)
        }
        let w = image.width, h = image.height
        guard let mask = CGContext(data: nil, width: w, height: h, bitsPerComponent: 8,
                                   bytesPerRow: w, space: CGColorSpaceCreateDeviceGray(),
                                   bitmapInfo: CGImageAlphaInfo.alphaOnly.rawValue),
              let data = mask.data else { return 0 }
        mask.draw(image, in: CGRect(x: 0, y: 0, width: w, height: h))
        let alpha = data.assumingMemoryBound(to: UInt8.self)
        let left = (0..<w).first { x in
            (0..<h).contains { y in alpha[y * w + x] >= 128 }
        } ?? 0
        let inset = max(0, min(0.10, CGFloat(left) / CGFloat(w) - 0.04))
        Self.portraitInsets.setObject(NSNumber(value: Double(inset)), forKey: image)
        return inset
    }

    private func swatchPortrait(_ image: CGImage) -> some View {
        let inset = leftInset(image)
        return GeometryReader { window in
            // Bowser and Donkey Kong have low chins. Limit vertical zoom at the plate.
            let width = window.size.width / (1 - inset)
            let limit = window.size.height * (player.ckind == Roster.bowser ? 1 : 1.1)
            let height = min(width, limit) * CGFloat(image.height) / CGFloat(image.width)
            Image(decorative: image, scale: 1)
                .resizable()
                .interpolation(.high)
                .frame(width: width, height: height)
                .offset(x: window.size.width - width)
        }
        .clipped()
    }

    private func narrowPortrait(_ image: CGImage) -> some View {
        let inset = leftInset(image)
        return GeometryReader { window in
            let aspect = CGFloat(image.width) / CGFloat(image.height)
            let width = max(window.size.width / (1 - inset), window.size.height * aspect)
            // Bias the crop toward the face when the portrait has a wide left margin.
            let overflow = width - window.size.width
            Image(decorative: image, scale: 1)
                .resizable()
                .interpolation(.high)
                .frame(width: width, height: width / aspect)
                .offset(x: -min(overflow, overflow / 2 + width * inset))
        }
    }

    private func costume(_ c: Int, width: CGFloat, narrow: Bool) -> some View {
        let selected = c == player.costume
        let taken = players.costumeTaken(index, c)
        let tile = RoundedRectangle(cornerRadius: 4, style: .continuous)
        return Button {
            players.editing = index
            if !selected { players.setCostume(index, c) }
        } label: {
            ZStack {
                if let image = Roster.portrait(ckind: player.ckind, costume: c) {
                    if narrow {
                        narrowPortrait(image)
                    } else {
                        swatchPortrait(image)
                    }
                } else {
                    Text("\(c + 1)").font(.system(size: 12, weight: .bold))
                }
                if taken {
                    Image(systemName: "xmark").font(.system(size: 9, weight: .bold))
                }
            }
            .frame(width: width, height: 37)
            .clipShape(tile)
            .background {
                if selected {
                    tile.fill(mid)
                } else {
                    tile.fill(LinearGradient(colors: [base, Color(cardRGB: 0x51515c)],
                                             startPoint: .top, endPoint: .bottom))
                }
            }
            .overlay(tile.strokeBorder(selected ? .white : .gray, lineWidth: 1))
            .overlay(tile.inset(by: -1).stroke(selected ? gold : .clear, lineWidth: 2))
            .opacity(taken ? 0.35 : 1)
            .contentShape(Rectangle())
        }
        .buttonStyle(.plain)
        .accessibilityLabel("Costume \(c + 1)")
        .accessibilityAddTraits(selected ? .isSelected : [])
        .help(taken ? "P\(2 - index) wears this costume" : "Costume \(c + 1)")
    }

    private var levelRow: some View {
        HStack(spacing: 6) {
            MText("Level", size: 17)
            levelButton("minus", enabled: player.level > 1, delta: -1)
            MText("\(player.level)", size: 22)
                .foregroundStyle(gold)
                .frame(width: 16)
            levelButton("plus", enabled: player.level < 9, delta: 1)
        }
        .frame(maxWidth: .infinity)
        .frame(height: 29)
        .background(LinearGradient(colors: [Color(cardRGB: 0x353543), base],
                                   startPoint: .top, endPoint: .bottom))
        .overlay(alignment: .top) { Color.white.opacity(0.25).frame(height: 1) }
    }

    private func levelButton(_ symbol: String, enabled: Bool, delta: Int) -> some View {
        let tile = RoundedRectangle(cornerRadius: 6, style: .continuous)
        return StepButton(symbol: symbol, enabled: enabled) {
            select()
            players.setLevel(index, player.level + delta)
        }
        .background(tile.fill(LinearGradient(colors: [Color(cardRGB: 0x59596b), base],
                                             startPoint: .top, endPoint: .bottom)))
        .overlay(tile.strokeBorder(.white.opacity(enabled ? 0.6 : 0.2)).allowsHitTesting(false))
    }
}

/// Melee's font size that fits `text` into `width` points, at most `size`.
func fittedSize(_ text: String, size: CGFloat, width: CGFloat) -> CGFloat {
    let w = MeleeFont.width(text, size: size)
    return w > width ? floor(size * width / w) : size
}

// MARK: - Character grid

struct CharacterGrid: View {
    @ObservedObject var players: PlayerSettings
    @ObservedObject private var assets = GameAssets.shared

    static let spacing: CGFloat = 3
    static let tileWidth: CGFloat = (336 - 8 * spacing) / 9

    var body: some View {
        let rows = assets.ready ? Roster.rows() : []
        VStack(spacing: Self.spacing) {
            if rows.isEmpty {
                MText("Loading characters...", size: 16)
                    .foregroundStyle(.secondary)
                    .frame(maxWidth: .infinity, minHeight: 90)
            }
            ForEach(Array(rows.enumerated()), id: \.offset) { index, row in
                // Roster.rows() gives Melee's fighters three rows, then the added ones.
                if index == 3 {
                    MText("Mod fighters", size: 15)
                        .foregroundStyle(.secondary)
                        .frame(maxWidth: .infinity, alignment: .leading)
                        .padding(.top, 6 - Self.spacing)
                }
                HStack(spacing: Self.spacing) {
                    ForEach(row) { fighter in
                        FighterTile(fighter: fighter, players: players)
                    }
                }
            }
        }
        .frame(maxWidth: .infinity)
    }
}

struct FighterTile: View {
    let fighter: Fighter
    @ObservedObject var players: PlayerSettings
    @State private var hovering = false

    private let width = CharacterGrid.tileWidth
    private var height: CGFloat { width * 56 / 64 }

    var body: some View {
        let editColor = PlayerColor.of(players.editing)
        Button {
            players.pick(fighter)
        } label: {
            ZStack(alignment: .topLeading) {
                icon
                badges
            }
            .frame(width: width, height: height)
            .clipShape(RoundedRectangle(cornerRadius: 3, style: .continuous))
            .overlay(
                RoundedRectangle(cornerRadius: 3, style: .continuous)
                    .strokeBorder(editColor, lineWidth: hovering ? 2 : 0)
            )
            .scaleEffect(hovering ? 1.06 : 1)
            .animation(.easeOut(duration: 0.1), value: hovering)
        }
        .buttonStyle(.plain)
        .zIndex(hovering ? 1 : 0)
        .accessibilityLabel(fighter.name)
        .help(fighter.name)
        .onHover { inside in
            hovering = inside
            if inside { MenuSound.move.play() }
        }
    }

    /// The top of an added fighter's first portrait, cut to the icon's shape.
    private var portraitFace: CGImage? {
        guard Roster.added.contains(fighter.ckind),
              let portrait = GameImages.portrait(ckind: fighter.ckind, costume: 0) else { return nil }
        let w = portrait.width
        return portrait.cropping(to: CGRect(x: 0, y: 0, width: w, height: w * 56 / 64))
    }

    @ViewBuilder private var icon: some View {
        let iconImage = GameImages.icon(fighter.rosterIndex)
        // An added fighter whose disc icon is another fighter's placeholder has none (assets.c):
        // the top of its first portrait stands in, under a name strip like Melee's.
        let face = iconImage == nil ? portraitFace : nil
        let strip = fighter.isSheik ? "SHEIK" : face != nil ? fighter.name.uppercased() : nil
        ZStack(alignment: .bottom) {
            if let image = iconImage ?? face {
                Image(decorative: image, scale: 1)
                    .resizable()
                    .interpolation(.high)
                    .frame(width: width, height: height)
            } else {
                Color.primary.opacity(0.1)
            }
            if let strip {
                // Zelda's face icon, its name strip relabeled for Sheik.
                Rectangle()
                    .fill(Color.black)
                    .frame(height: height * 15 / 56)
                MText(strip, size: fittedSize(strip, size: height * 0.32, width: width * 0.9))
                    .foregroundStyle(.white)
                    .padding(.bottom, height * 0.01)
            }
        }
    }

    /// P1 / P2 on the characters they have picked.
    private var badges: some View {
        HStack(spacing: 1) {
            ForEach(0..<2, id: \.self) { i in
                if players.players[i].ckind == fighter.ckind {
                    Text("P\(i + 1)")
                        .font(.system(size: 7, weight: .heavy))
                        .foregroundStyle(.white)
                        .padding(.horizontal, 2)
                        .background(RoundedRectangle(cornerRadius: 2).fill(PlayerColor.of(i)))
                }
            }
        }
        .padding(1)
    }
}
