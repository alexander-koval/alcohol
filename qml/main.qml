import QtQuick 2.11
import QtQuick.Controls 2.4
import QtQuick.Controls.Material 2.3
import StatusBar 0.1
import "controls" as Controls

ApplicationWindow {
    id: window
    visible: true
    width: 360
    height: 640
    title: qsTr("Stack")

    header: ToolBar {
        contentHeight: toolButton.implicitHeight

        ToolButton {
            id: toolButton
            text: stackView.depth > 1 ? "\u25C0" : "\u2630"
            Material.primary: Material.Blue
            font.pixelSize: Qt.application.font.pixelSize * 1.6
            onClicked: {
                if (stackView.depth > 1) {
                    stackView.pop()
                } else {
                    drawer.open()
                }
            }
        }

        Label {
            text: stackView.currentItem.title
            anchors.centerIn: parent
        }
    }

    Material.theme: Material.Light

    StatusBar {
        color: Material.color(Material.Blue, Material.Shade700)
    }

    Drawer {
        id: drawer
        width: window.width * 0.66
        height: window.height

        Column {
            anchors.fill: parent

            ItemDelegate {
                text: qsTr("Page 1")
                width: parent.width
                onClicked: {
                    stackView.push("Page1Form.qml")
                    drawer.close()
                }
            }
            ItemDelegate {
                text: qsTr("Page 2")
                width: parent.width
                onClicked: {
                    stackView.push("Page2Form.qml")
//                    snackBar.open("Test text dfdfe fsdfs e fsdfsefsd fsefsd sfes fdsfdsefsdfe sdfsefsdfs", "Good")
                    drawer.close()
                }
            }
        }
    }

    StackView {
        id: stackView
        initialItem: "HomeForm.qml"
        anchors.fill: parent
    }

    Controls.SnackBar {
        id: snackBar
        duration: 5000

        onClicked: {
            snackBar.close()
        }
    }
}
