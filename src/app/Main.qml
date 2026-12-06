import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import MemoRe

Window {
    id: root
    width: 520
    height: 680
    minimumWidth: 360
    minimumHeight: 540
    visible: true
    title: "MemoRe"
    color: theme.bg

    QtObject {
        id: theme
        readonly property color bg: "black"
        readonly property color surface: Qt.alpha("black", 0.92)
        readonly property color tile: Qt.alpha("white", 0.08)
        readonly property color border: Qt.alpha("white", 0.16)
        readonly property color fg: "white"
        readonly property color fgMuted: "grey"
        readonly property color fgDim: Qt.alpha("white", 0.35)
        readonly property color accent: "deepskyblue"
        readonly property color streak: "skyblue"
        readonly property color audio: "gold"
    }

    SessionController {
        id: ctrl
    }

    Shortcut {
        sequence: "A"
        autoRepeat: false
        onActivated: ctrl.respondPosition()
    }

    Shortcut {
        sequence: "L"
        autoRepeat: false
        onActivated: ctrl.respondAudio()
    }

    Shortcut {
        sequence: "M"
        autoRepeat: false
        onActivated: ctrl.muted = !ctrl.muted
    }

    Shortcut {
        sequence: "Space"
        autoRepeat: false
        onActivated: {
            if (ctrl.running || ctrl.paused)
                ctrl.togglePause();
            else if (ctrl.completed)
                ctrl.applyVerdictAndStart();
            else
                ctrl.startSession();
        }
    }

    Item {
        id: stage
        anchors.fill: parent
        anchors.margins: 24

        readonly property var cellMap: [0, 1, 2, 3, -1, 4, 5, 6, 7]
        readonly property var audioLabels: ["C", "H", "K", "L", "Q", "R", "S", "T"]

        ColumnLayout {
            anchors.fill: parent
            spacing: 20

            RowLayout {
                Layout.fillWidth: true
                spacing: 12

                RowLayout {
                    spacing: 6

                    Button {
                        text: "-"
                        focusPolicy: Qt.NoFocus
                        enabled: !ctrl.running && !ctrl.paused && ctrl.nLevel > 1
                        onClicked: ctrl.nLevel -= 1
                    }

                    Label {
                        text: ctrl.nLevel + "-Back"
                        color: theme.fg
                        font.pixelSize: 18
                        font.bold: true
                        Layout.minimumWidth: 76
                        horizontalAlignment: Text.AlignHCenter
                    }

                    Button {
                        text: "+"
                        focusPolicy: Qt.NoFocus
                        enabled: !ctrl.running && !ctrl.paused && ctrl.nLevel < 12
                        onClicked: ctrl.nLevel += 1
                    }
                }

                Item {
                    Layout.fillWidth: true
                }

                Label {
                    text: ctrl.totalTrials > 0 ? (ctrl.trialIndex + " / " + ctrl.totalTrials) : "Ready"
                    color: theme.fgMuted
                    font.pixelSize: 15
                }

                Label {
                    text: "Streak " + ctrl.streak
                    color: theme.streak
                    font.pixelSize: 15
                    visible: ctrl.running || ctrl.paused
                }
            }

            Item {
                Layout.fillWidth: true
                Layout.fillHeight: true

                GridLayout {
                    id: board
                    readonly property real side: Math.min(parent.width, parent.height)
                    width: side
                    height: side
                    anchors.centerIn: parent
                    columns: 3
                    rowSpacing: 10
                    columnSpacing: 10

                    Repeater {
                        model: 9

                        Item {
                            required property int index
                            readonly property int sym: stage.cellMap[index]
                            readonly property bool isCenter: index === 4
                            readonly property bool lit: !isCenter && ctrl.stimVisible && sym === ctrl.activePos

                            Layout.fillWidth: true
                            Layout.fillHeight: true

                            Rectangle {
                                anchors.fill: parent
                                visible: !parent.isCenter
                                radius: 12
                                color: parent.lit ? theme.accent : theme.tile
                                border.color: theme.border
                                border.width: 1
                            }
                        }
                    }
                }

                Label {
                    anchors.centerIn: board
                    visible: !ctrl.completed
                    readonly property bool hasAudio: ctrl.showAudioText && ctrl.stimVisible && ctrl.activeAudio >= 0
                    text: hasAudio ? stage.audioLabels[ctrl.activeAudio] : (ctrl.paused ? "II" : "+")
                    color: hasAudio ? theme.audio : theme.fgDim
                    font.pixelSize: hasAudio ? 40 : 28
                    font.bold: true
                }

                Rectangle {
                    anchors.centerIn: parent
                    width: Math.min(parent.width, 320)
                    height: 230
                    radius: 14
                    color: theme.surface
                    border.color: theme.border
                    border.width: 1
                    visible: ctrl.completed

                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 20
                        spacing: 10

                        Label {
                            text: ctrl.verdictText
                            color: theme.accent
                            font.pixelSize: 22
                            font.bold: true
                            Layout.alignment: Qt.AlignHCenter
                        }

                        Label {
                            text: "Accuracy: " + Math.round(ctrl.accuracy * 100) + "%"
                            color: theme.fg
                            font.pixelSize: 16
                            Layout.alignment: Qt.AlignHCenter
                        }

                        Label {
                            text: "Points: " + ctrl.totalPoints + "  |  Max Streak: " + ctrl.maxStreak
                            color: theme.fgMuted
                            font.pixelSize: 14
                            Layout.alignment: Qt.AlignHCenter
                        }

                        Button {
                            text: "Next Session"
                            focusPolicy: Qt.NoFocus
                            Layout.alignment: Qt.AlignHCenter
                            Layout.topMargin: 8
                            onClicked: ctrl.applyVerdictAndStart()
                        }
                    }
                }
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 12

                Button {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 52
                    text: "Position (A)"
                    focusPolicy: Qt.NoFocus
                    enabled: ctrl.running
                    highlighted: ctrl.posPressed
                    onClicked: ctrl.respondPosition()
                }

                Button {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 52
                    text: "Audio (L)"
                    focusPolicy: Qt.NoFocus
                    enabled: ctrl.running
                    highlighted: ctrl.audioPressed
                    onClicked: ctrl.respondAudio()
                }
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 12

                Button {
                    Layout.fillWidth: true
                    text: ctrl.running ? "Pause" : (ctrl.paused ? "Resume" : "Start")
                    focusPolicy: Qt.NoFocus
                    onClicked: {
                        if (ctrl.running || ctrl.paused)
                            ctrl.togglePause();
                        else
                            ctrl.startSession();
                    }
                }

                Button {
                    Layout.fillWidth: true
                    text: "Stop"
                    focusPolicy: Qt.NoFocus
                    enabled: ctrl.running || ctrl.paused
                    onClicked: ctrl.stopSession()
                }

                Button {
                    text: ctrl.muted ? "Muted (M)" : "Audio On (M)"
                    focusPolicy: Qt.NoFocus
                    highlighted: ctrl.muted
                    onClicked: ctrl.muted = !ctrl.muted
                }

                Button {
                    text: ctrl.showAudioText ? "Hide Letter" : "Show Letter"
                    focusPolicy: Qt.NoFocus
                    highlighted: ctrl.showAudioText
                    onClicked: ctrl.showAudioText = !ctrl.showAudioText
                }
            }
        }
    }
}
