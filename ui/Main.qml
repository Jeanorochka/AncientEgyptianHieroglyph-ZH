pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Basic
import QtQuick.Layouts
import QtCore

ApplicationWindow {
    id: win
    width: 1080
    height: 750
    minimumWidth: 760
    minimumHeight: 540
    visible: true
    title: lang("塞什  ·  古埃及语与简体中文", "Sesh  ·  Middle Egyptian and Simplified Chinese")
    color: "#141619"
    palette.highlight: "#574b35"
    palette.highlightedText: "#fff5db"
    palette.text: fg
    palette.base: panel
    palette.window: color
    palette.windowText: fg
    palette.buttonText: fg
    palette.button: panel
    palette.placeholderText: subtle

    // Exposed as a context property by the Qt application.
    // qmllint disable unqualified
    readonly property var backend: engine
    // qmllint enable unqualified
    readonly property color fg: "#f0eee8"
    readonly property color muted: "#a6aaaf"
    readonly property color subtle: "#858b92"
    readonly property color gold: "#efcb8b"
    readonly property color line: "#34383d"
    readonly property color panel: "#1d2024"
    readonly property color hover: "#2b3036"
    readonly property color warning: "#f1a18c"
    readonly property int gutter: width < 900 ? 20 : 34
    readonly property bool compact: height < 650
    property alias english: preferences.english
    property bool inDictionary: false
    property string mode: "auto"
    property var result: ({output: "", direction: "zh", tokens: [], unknown: 0, transliteration: ""})
    readonly property bool toEgyptian: mode === "auto" ? result.direction === "zh" : mode === "zh"
    readonly property string chinese: lang("简体中文", "Simplified Chinese")
    readonly property string egyptian: lang("中古埃及语", "Middle Egyptian")
    readonly property string automatic: lang("自动检测", "Detect language")
    readonly property string copyLabel: lang("复制", "Copy")
    readonly property string clearLabel: lang("清空", "Clear")
    readonly property int maxLength: 4096
    readonly property bool tooLong: source.text.length > maxLength

    Settings {
        id: preferences
        property bool english: false
    }
    function lang(zh, en) { return english ? en : zh }
    function notify(message) {
        toastText.text = message
        toastTimer.restart()
    }
    function copy(text) {
        if (!text) return
        win.backend.copy(text)
        notify(lang("已复制到剪贴板", "Copied to clipboard"))
    }
    function refresh() {
        delay.stop()
        result = tooLong ? {output: "", direction: "zh", tokens: [], transliteration: "", unknown: 0}
                         : win.backend.translate(source.text, mode)
    }
    function use(text, direction) {
        inDictionary = false
        mode = direction
        source.text = text
        source.cursorPosition = source.length
        refresh()
        source.forceActiveFocus()
    }
    function showDictionary(query) {
        inDictionary = true
        searchField.text = query
        searchField.forceActiveFocus()
        searchField.selectAll()
        dictionary.update()
    }
    function swap() {
        refresh()
        if (result.unknown) return
        if (!result.output) {
            mode = toEgyptian ? "egy" : "zh"
            refresh()
        } else {
            use(result.output, toEgyptian ? "egy" : "zh")
        }
    }

    Timer { id: delay; interval: 85; onTriggered: win.refresh() }
    Timer { id: searchDelay; interval: 95; onTriggered: dictionary.update() }
    Shortcut { sequences: [StandardKey.Find]; onActivated: win.showDictionary(searchField.text) }
    Shortcut { sequence: "Ctrl+1"; onActivated: { win.inDictionary = false; source.forceActiveFocus() } }
    Shortcut { sequence: "Ctrl+2"; onActivated: win.showDictionary(searchField.text) }
    Shortcut { sequence: "Ctrl+Return"; enabled: !win.inDictionary; onActivated: { win.refresh(); win.copy(win.result.output) } }
    Component.onCompleted: {
        source.forceActiveFocus()
        source.text = "我的名字"
        refresh()
        source.selectAll()
    }

    component Caption: Text {
        color: win.fg
        font.pixelSize: 14
        textFormat: Text.PlainText
        verticalAlignment: Text.AlignVCenter
    }
    component ActionButton: Button {
        id: action
        property bool selected: false
        property bool outlined: false
        property bool accent: false
        property int size: 14
        property string hint: ""
        horizontalPadding: 12
        verticalPadding: 5
        implicitHeight: Math.max(34, implicitContentHeight + 10)
        opacity: enabled ? 1 : 0.44
        Accessible.name: hint || text
        ToolTip.visible: hovered && !!hint
        ToolTip.text: hint
        ToolTip.delay: 500
        contentItem: Caption {
            text: action.text
            color: action.selected || action.accent ? win.gold : action.hovered ? win.fg : win.muted
            font.pixelSize: action.size
            font.weight: action.selected ? Font.DemiBold : Font.Medium
            horizontalAlignment: Text.AlignHCenter
        }
        background: Rectangle {
            radius: 7
            color: action.down ? "#40382b" : action.hovered ? win.hover
                 : action.selected ? "#393226" : "transparent"
            border.width: action.visualFocus || action.outlined ? 1 : 0
            border.color: action.visualFocus ? win.gold : win.line
        }
        HoverHandler { cursorShape: Qt.PointingHandCursor }
    }
    component Rule: Rectangle {
        color: win.line
        implicitHeight: 1
        Layout.fillWidth: true
    }
    component Editor: TextArea {
        selectByMouse: true
        textFormat: TextEdit.PlainText
        wrapMode: TextEdit.Wrap
        color: win.fg
        placeholderTextColor: win.subtle
        persistentSelection: false
        padding: 3
        background: null
        Keys.onTabPressed: nextItemInFocusChain().forceActiveFocus(Qt.TabFocusReason)
        font.pixelSize: 26
    }

    header: Rectangle {
        height: win.compact ? 59 : 72
        color: win.color
        Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 1; color: win.line }
        RowLayout {
            anchors.fill: parent
            anchors.leftMargin: win.gutter
            anchors.rightMargin: win.gutter
            spacing: 9
            Caption { text: "𓂀"; color: win.gold; font.pixelSize: 34 }
            Caption { text: "Sesh"; font.pixelSize: 24; font.weight: Font.DemiBold }
            Rectangle {
                implicitWidth: 1; implicitHeight: 24; color: win.line
                Layout.leftMargin: win.gutter - 5; Layout.rightMargin: 13
            }
            ActionButton {
                text: win.lang("翻译", "Translate")
                selected: !win.inDictionary
                onClicked: { win.inDictionary = false; source.forceActiveFocus() }
            }
            ActionButton {
                text: win.lang("词典", "Dictionary")
                selected: win.inDictionary
                onClicked: win.showDictionary(searchField.text)
            }
            Item { Layout.fillWidth: true }
            ActionButton {
                text: "简体中文"
                accent: !win.english
                onClicked: win.english = false
            }
            Rectangle { implicitWidth: 1; implicitHeight: 16; color: win.line }
            ActionButton {
                text: "English"
                accent: win.english
                onClicked: win.english = true
            }
        }
    }

    ColumnLayout {
        id: translator
        anchors.fill: parent
        anchors.leftMargin: win.gutter
        anchors.rightMargin: win.gutter
        anchors.topMargin: win.compact ? 14 : 26
        anchors.bottomMargin: 8
        visible: !win.inDictionary
        spacing: win.compact ? 7 : 13
        Rectangle {
            id: card
            Layout.fillWidth: true
            Layout.preferredHeight: Math.round(translator.height * 0.46)
            Layout.minimumHeight: 190
            color: win.panel
            border.color: win.line
            radius: 14
            readonly property int inset: win.width < 900 ? 14 : 22
            readonly property int barHeight: win.compact ? 50 : 60
            Rectangle {
                y: card.barHeight; x: 1; width: card.width - 2; height: 1; color: win.line
            }
            Rectangle {
                x: Math.floor(card.width / 2)
                y: card.barHeight
                height: card.height - y - 1; width: 1; color: win.line
            }
            Row {
                height: card.barHeight
                x: card.inset - 9
                spacing: 6
                ActionButton {
                    id: language
                    anchors.verticalCenter: parent.verticalCenter
                    text: (win.mode === "auto" ? win.automatic : win.toEgyptian ? win.chinese : win.egyptian) + "  ▾"
                    accent: true
                    onClicked: choices.open()
                    Menu {
                        id: choices
                        y: language.height + 2
                        width: 210
                        padding: 5
                        background: Rectangle { radius: 9; color: win.panel; border.color: win.line }
                        MenuItem { text: win.automatic; onTriggered: { win.mode = "auto"; win.refresh() } }
                        MenuItem { text: win.chinese; onTriggered: { win.mode = "zh"; win.refresh() } }
                        MenuItem { text: win.egyptian; onTriggered: { win.mode = "egy"; win.refresh() } }
                    }
                }
                Caption {
                    anchors.verticalCenter: parent.verticalCenter
                    visible: win.mode === "auto" && !!source.text.trim() && !win.tooLong
                    text: win.toEgyptian ? win.chinese : win.egyptian
                    color: win.muted
                    font.pixelSize: 13
                }
            }
            ActionButton {
                x: Math.round((card.width - width) / 2)
                y: Math.round((card.barHeight - height) / 2)
                text: "⇄"; size: 21; outlined: true
                enabled: !win.tooLong && !win.result.unknown
                hint: win.lang("交换语言", "Swap languages")
                onClicked: win.swap()
            }
            Caption {
                x: card.width / 2 + 42; height: card.barHeight
                text: win.toEgyptian ? win.egyptian : win.chinese
                font.weight: Font.Medium
            }
            ScrollView {
                id: inputView
                x: card.inset; y: card.barHeight + 10
                width: card.width / 2 - 2 * card.inset
                height: card.height - y - 53
                clip: true
                ScrollBar.horizontal.policy: ScrollBar.AlwaysOff
                Editor {
                    id: source
                    objectName: "sourceText"
                    Accessible.name: win.lang("原文", "Source text")
                    placeholderText: win.lang("输入中文或古埃及象形文字", "Enter Chinese or hieroglyphs")
                    font.pixelSize: source.text ? (win.toEgyptian ? 27 : 36) : 18
                    onTextChanged: delay.restart()
                    onInputMethodComposingChanged: if (!inputMethodComposing) delay.restart()
                }
            }
            ScrollView {
                x: card.width / 2 + card.inset
                y: inputView.y; width: inputView.width; height: inputView.height
                clip: true
                ScrollBar.horizontal.policy: ScrollBar.AlwaysOff
                Editor {
                    objectName: "resultText"
                    Accessible.name: win.lang("译文", "Translation")
                    readOnly: true
                    text: win.result.output
                    placeholderText: win.lang("译文", "Translation")
                    color: win.toEgyptian ? win.gold : win.fg
                    font.pixelSize: text ? (win.toEgyptian ? 39 : 27) : 18
                }
            }
            Row {
                x: card.inset - 8; y: card.height - 46; spacing: 1
                ActionButton {
                    text: win.lang("粘贴", "Paste")
                    onClicked: { source.forceActiveFocus(); source.paste() }
                }
                ActionButton {
                    text: win.clearLabel; enabled: source.length > 0
                    onClicked: { source.clear(); win.refresh(); source.forceActiveFocus() }
                }
            }
            RowLayout {
                x: card.width / 2 + card.inset + 3; y: card.height - 46
                width: inputView.width + 3
                Caption {
                    Layout.fillWidth: true
                    text: win.result.transliteration
                    color: win.muted; font.pixelSize: 17
                    elide: Text.ElideRight
                    ToolTip.visible: readingHover.hovered && !!text
                    ToolTip.text: win.lang("点击复制转写", "Copy transliteration")
                    HoverHandler { id: readingHover; cursorShape: Qt.PointingHandCursor }
                    TapHandler { onTapped: win.copy(win.result.transliteration) }
                }
                ActionButton {
                    text: win.copyLabel
                    outlined: true; accent: true; enabled: !!win.result.output
                    onClicked: { win.refresh(); win.copy(win.result.output) }
                }
            }
        }
        RowLayout {
            Layout.fillWidth: true
            spacing: 9
            Caption {
                color: win.muted
                font.pixelSize: 13
                text: win.lang("示例", "Try")
            }
            Repeater {
                model: ["我的名字", "他的房子", "𓂋𓈖𓀀", "𓋴𓈖"]
                ActionButton {
                    required property string modelData
                    text: modelData; outlined: true
                    size: modelData.charCodeAt(0) >= 0xd800 ? 18 : 14
                    onClicked: win.use(modelData, "auto")
                }
            }
            Item { Layout.fillWidth: true }
            Caption {
                text: win.tooLong ? win.lang("请缩短文本", "Shorten the input")
                     : win.result.unknown ? win.lang("未识别", "Unrecognized") + " · " + win.result.unknown : ""
                color: win.warning
            }
        }
        RowLayout {
            Layout.topMargin: win.compact ? 2 : 9
            Layout.fillWidth: true
            Caption {
                text: win.lang("词义与语法", "Words and grammar")
                font.pixelSize: 18; font.weight: Font.DemiBold
            }
            Item { Layout.fillWidth: true }
            Caption {
                text: win.lang("点击词条查看详情", "Select an entry to look it up")
                color: win.subtle; font.pixelSize: 13
                visible: breakdown.count > 0
            }
        }
        Rule {}
        ListView {
            id: breakdown
            Layout.fillHeight: true; Layout.fillWidth: true
            clip: true
            model: win.result.tokens
            boundsBehavior: Flickable.StopAtBounds
            ScrollBar.vertical: ScrollBar {}
            Caption {
                anchors.centerIn: parent
                visible: breakdown.count === 0
                color: win.muted
                text: win.tooLong ? win.lang("每次最多输入 4096 个 UTF-16 编码单元", "Maximum input length is 4,096 UTF-16 code units")
                      : win.lang("输入原文后可查看逐词分析", "Enter a phrase to see the breakdown")
            }
            delegate: ItemDelegate {
                id: token
                required property var modelData
                readonly property var t: modelData
                width: breakdown.width - 10
                leftPadding: 5; rightPadding: 10
                topPadding: 10; bottomPadding: 11
                implicitHeight: Math.max(60, parts.implicitHeight + 21)
                enabled: t.kind !== "punctuation"
                Accessible.name: t.source + " " + t.target
                onClicked: win.showDictionary(t.source)
                background: Rectangle {
                    color: token.hovered || token.visualFocus ? win.panel : "transparent"
                    Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 1; color: win.line }
                }
                contentItem: RowLayout {
                    id: parts
                    spacing: 12
                    Caption {
                        Layout.preferredWidth: token.width * 0.14
                        text: token.t.source
                        wrapMode: Text.Wrap
                        font.pixelSize: win.toEgyptian ? 18 : 24
                    }
                    Caption {
                        Layout.preferredWidth: token.width * 0.15
                        text: token.t.target
                        wrapMode: Text.Wrap
                        font.pixelSize: win.toEgyptian ? 24 : 18
                        color: win.gold
                    }
                    Caption {
                        Layout.preferredWidth: token.width * 0.13
                        wrapMode: Text.Wrap
                        text: token.t.reading; color: win.muted
                        font.pixelSize: 16
                    }
                    Caption {
                        Layout.preferredWidth: win.english ? 92 : 56
                        text: ({
                            "grammar": win.lang("语法", "Grammar"),
                            "word": win.lang("词汇", "Word"),
                            "sign": win.lang("符号", "Sign"),
                            "ambiguous": win.lang("多义", "Ambiguous"),
                            "unknown": win.lang("未知", "Unknown"),
                            "punctuation": win.lang("标点", "Punctuation")
                        })[token.t.kind] || ""
                        font.pixelSize: 13
                        color: token.t.kind === "grammar" ? "#8fcbbe"
                             : token.t.kind === "unknown" ? win.warning
                             : token.t.kind === "ambiguous" ? win.gold : win.muted
                    }
                    Caption {
                        Layout.fillWidth: true
                        text: [token.t.alternatives, token.t.note].filter(Boolean).join("  ·  ")
                        color: win.muted; wrapMode: Text.Wrap
                    }
                }
            }
        }
    }

    ColumnLayout {
        id: dictionary
        anchors.fill: parent
        anchors.leftMargin: win.gutter; anchors.rightMargin: win.gutter
        anchors.topMargin: win.compact ? 14 : 26
        anchors.bottomMargin: 15
        visible: win.inDictionary
        spacing: 16
        property var rows: []
        readonly property var entry: rows[entries.currentIndex] || null
        function update() {
            searchDelay.stop()
            rows = win.backend.search(searchField.text.trim(), win.backend.count)
            entries.currentIndex = rows.length ? 0 : -1
            entries.positionViewAtBeginning()
        }
        RowLayout {
            spacing: 16
            TextField {
                id: searchField
                objectName: "dictionaryQuery"
                Layout.fillWidth: true
                implicitHeight: 48
                font.pixelSize: 17
                color: win.fg
                selectByMouse: true
                placeholderText: win.lang("搜索中文、象形文字、转写或加德纳编号", "Search Chinese, hieroglyphs, transliteration or Gardiner code")
                Accessible.name: placeholderText
                leftPadding: 16; rightPadding: clearSearch.width + 12
                background: Rectangle {
                    color: win.panel; border.color: searchField.activeFocus ? win.gold : win.line; radius: 10
                }
                ActionButton {
                    id: clearSearch
                    text: "×"; size: 20; hint: win.clearLabel
                    visible: !!searchField.text
                    anchors.right: parent.right; anchors.rightMargin: 6
                    anchors.verticalCenter: parent.verticalCenter
                    onClicked: { searchField.clear(); searchField.forceActiveFocus() }
                }
                onTextChanged: searchDelay.restart()
                onAccepted: { if (searchDelay.running) dictionary.update(); entries.forceActiveFocus() }
                Keys.onDownPressed: entries.incrementCurrentIndex()
                Keys.onUpPressed: entries.decrementCurrentIndex()
                Keys.onEscapePressed: clear()
            }
            Caption {
                color: win.muted
                text: win.lang("词条", "Entries") + "   " + entries.count + " / " + win.backend.count
            }
        }
        RowLayout {
            Layout.fillWidth: true; Layout.fillHeight: true
            spacing: 18
            ListView {
                id: entries
                Layout.preferredWidth: dictionary.width * 0.46
                Layout.fillHeight: true
                clip: true
                model: dictionary.rows
                boundsBehavior: Flickable.StopAtBounds
                keyNavigationWraps: true
                ScrollBar.vertical: ScrollBar {}
                delegate: ItemDelegate {
                    id: row
                    required property var modelData
                    required property int index
                    width: entries.width - 11; height: 58
                    horizontalPadding: 12
                    highlighted: ListView.isCurrentItem
                    Accessible.name: modelData.zh + " " + modelData.reading
                    onClicked: { entries.currentIndex = index; entries.forceActiveFocus() }
                    background: Rectangle {
                        color: row.highlighted ? "#383226" : row.hovered ? win.hover : "transparent"
                        radius: 8
                    }
                    contentItem: RowLayout {
                        spacing: 11
                        Caption {
                            Layout.preferredWidth: row.width * 0.28
                            font.pixelSize: 23; text: row.modelData.glyph
                            color: win.gold; elide: Text.ElideRight
                        }
                        Caption {
                            Layout.fillWidth: true
                            font.pixelSize: 16; text: row.modelData.zh
                            elide: Text.ElideRight
                        }
                        Caption {
                            Layout.maximumWidth: row.width * 0.27
                            text: row.modelData.reading || row.modelData.code
                            color: win.muted; elide: Text.ElideRight
                        }
                    }
                }
            }
            Rectangle {
                Layout.fillWidth: true; Layout.fillHeight: true
                color: win.panel; radius: 14; border.color: win.line
                Caption {
                    visible: !dictionary.entry
                    anchors.centerIn: parent
                    text: win.lang("没有匹配的词条", "No matching entries")
                    color: win.muted
                }
                ScrollView {
                    id: details
                    visible: !!dictionary.entry
                    anchors.fill: parent; anchors.margins: win.compact ? 14 : 21
                    clip: true
                    contentWidth: availableWidth
                    ScrollBar.horizontal.policy: ScrollBar.AlwaysOff
                    readonly property var field: dictionary.entry || ({})
                    onFieldChanged: ScrollBar.vertical.position = 0
                    ColumnLayout {
                        width: details.availableWidth - 12
                        spacing: win.compact ? 8 : 16
                        RowLayout {
                            Layout.fillWidth: true
                            Caption {
                                Layout.fillWidth: true
                                color: win.muted; font.pixelSize: 13
                                text: details.field.code || win.lang("词条", "Dictionary entry")
                                wrapMode: Text.Wrap
                            }
                            ActionButton {
                                text: win.lang("复制象形文字", "Copy glyphs"); outlined: true
                                onClicked: win.copy(details.field.glyph)
                            }
                        }
                        Caption {
                            Layout.fillWidth: true
                            color: win.gold; font.pixelSize: win.compact ? 39 : 49
                            text: details.field.glyph || ""; wrapMode: Text.Wrap
                        }
                        Caption {
                            visible: !!text; Layout.fillWidth: true
                            text: details.field.reading || ""; font.pixelSize: 20
                            wrapMode: Text.Wrap
                            TapHandler { onTapped: win.copy(details.field.reading) }
                            HoverHandler { cursorShape: Qt.PointingHandCursor }
                        }
                        Rule {}
                        Caption {
                            Layout.fillWidth: true; font.pixelSize: 22
                            text: details.field.zh || ""; wrapMode: Text.Wrap
                        }
                        Caption {
                            Layout.fillWidth: true; visible: !!text
                            text: details.field.note !== details.field.zh ? details.field.note || "" : ""
                            color: win.muted; font.pixelSize: 15
                            wrapMode: Text.Wrap; lineHeight: 1.25
                        }
                        RowLayout {
                            ActionButton {
                                accent: true; outlined: true
                                text: win.lang("在翻译中打开", "Open in translator")
                                onClicked: win.use(details.field.glyph, "egy")
                            }
                            ActionButton {
                                text: win.lang("复制中文", "Copy Chinese")
                                onClicked: win.copy(details.field.zh)
                            }
                        }
                    }
                }
            }
        }
    }

    footer: Rectangle {
        height: 34; color: win.color
        Rectangle { width: parent.width; height: 1; color: win.line }
        RowLayout {
            anchors.fill: parent; anchors.leftMargin: win.gutter; anchors.rightMargin: win.gutter
            spacing: 9
            Rectangle { implicitWidth: 6; implicitHeight: 6; radius: 3; color: "#8fcbbe" }
            Caption {
                text: win.lang("本地词典", "Offline dictionary") + "  ·  " + win.backend.count
                color: win.muted; font.pixelSize: 12
            }
            Item { Layout.fillWidth: true }
            Caption {
                text: win.lang("学习参考，部分拼写为近似形式", "Study aid · Some spellings are approximate")
                color: win.subtle; font.pixelSize: 12
            }
            Caption { text: "  ·  v2.0.0"; color: win.subtle; font.pixelSize: 12 }
        }
    }
    Timer { id: toastTimer; interval: 1500 }
    Rectangle {
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.bottom: parent.bottom; anchors.bottomMargin: 24
        z: 10; radius: 10
        color: win.gold
        height: toastText.implicitHeight + 20
        width: toastText.implicitWidth + 32
        opacity: toastTimer.running ? 1 : 0
        Behavior on opacity { NumberAnimation { duration: 130 } }
        Caption { id: toastText; anchors.centerIn: parent; color: win.color }
    }
}
