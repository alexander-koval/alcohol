import QtQuick 2.11
import QtQuick.Controls 2.4
import QtGraphicalEffects 1.12

Page {
//    anchors.fill: parent
    title: qsTr("Page 2")
    Label {
        text: qsTr("You are on Page 2.")
        anchors.centerIn: parent
    }

    Rectangle {
        anchors.fill: parent
        color: "green"
    }

    Item {
        anchors.fill: parent

        Image {
            id: bug
            source: "../resources/bug.png"
            sourceSize: Qt.size(parent.width, parent.height)
            smooth: true
            visible: false
            width: parent.width * 0.5
            height: parent.width * 0.5
            opacity: 0.5
        }

//        Image {
//            id: butterfly
//            source: "../resources/butterfly.png"
//            sourceSize: Qt.size(parent.width, parent.height)
//            smooth: true
//            visible: false
//        }

        Rectangle {
            id: rectMask
            width: bug.width
            height: bug.height
            smooth: true
            anchors.centerIn: parent
            visible: false
            radius: Math.max(width/2, height/2)
            color: "#00000000"
            LinearGradient {
                anchors.fill: parent
                start: Qt.point(0, 0)
                end: Qt.point(0, bug.height * 0.5)
                gradient: Gradient {
                    GradientStop { position: 0.0; color: "#FFFFFFFF" }
                    GradientStop { position: 1.0; color: "#00000000" }
                }
            }
        }


        OpacityMask {
            id: mask
//            invert: true
            width: bug.width
            height: bug.height
            source: bug
            maskSource: rectMask
        }

//        Rectangle {
//            width: 200
//            height: 100
//            gradient: Gradient {
//                GradientStop { position: 0; color: "white" }
//                GradientStop { position: 1; color: "black" }
//            }
//            Row {
//                opacity: 1
//                Item {
//                    id: foo
//                    width: 100; height: 100
//                    Rectangle {
//                        x: 5; y: 5; width: 60; height: 60; color: "red"
//                    }
//                    Rectangle {
//                        x: 20; y: 20; width: 60; height: 60; color: "#00000000"
//                    }
//                    Rectangle {
//                        x: 35; y: 35; width: 60; height: 60; color: "yellow"
//                        LinearGradient {
//                            anchors.fill: parent
//                            start: Qt.point(0, 0)
//                            end: Qt.point(0, 50)
//                            gradient: Gradient {
//                                GradientStop { position: 0.0; color: "#00FFFFFF" }
//                                GradientStop { position: 1.0; color: "#FFFFFFFF" }
//                            }
//                        }
//                    }
//                }
//                ShaderEffectSource {
//                    width: 100; height: 100
//                    sourceItem: foo
//                }
//            }
//        }
//        Blend {
//            anchors.fill: bug
//            source: bug
//            foregroundSource: rectMask
//            mode: "softLight"
//        }
    }
}
