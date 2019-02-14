import QtQuick 2.11
import QtQuick.Controls 2.4
import QtMultimedia 5.12
import QZXing 2.3
import FrameAnalyzer 1.0

Page {
//    anchors.fill: parent
    title: qsTr("Page 1")

    Camera {
        id: camera

        viewfinder.minimumFrameRate: 0
        viewfinder.maximumFrameRate: 1

        imageProcessing.whiteBalanceMode: CameraImageProcessing.WhiteBalanceAuto

        exposure {
            exposureCompensation: -1.0
            exposureMode:  Camera.ExposureAuto
        }

        flash.mode: Camera.FlashOff
        captureMode: Camera.CaptureVideo

        imageCapture {
            onImageCaptured: {
                imageToDecode.source = preview
                decoder.decodeImageQML(imageToDecode)
            }
        }

        Component.onCompleted: {
//            analyzer.source = camera
        }
    }

    VideoOutput {
        source: camera
        fillMode: VideoOutput.Stretch
        autoOrientation: true
        anchors.fill: parent
        focus: visible
    }

    Image {
        id: imageToDecode
        visible: false
    }

//    CaptureControls {

//    }

    QZXing {
        id: decoder
        onTagFound {

        }
    }

    FrameAnalyzer {
        id: analyzer
        source: camera

        onTagFound {

        }
    }

//    Timer {
//        repeat: true
//        interval: 1000
//        running: camera.imageCapture.ready
//        onTriggered: camera.imageCapture.capture()
//    }
}
