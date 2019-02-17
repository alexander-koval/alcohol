import QtQuick 2.11
import QtQuick.Controls 2.4
import QtMultimedia 5.12
import QZXing 2.3
import FrameAnalyzer 1.0
import BarcodeDecodeFilter 1.0

Page {
//    anchors.fill: parent
    title: qsTr("Page 1")

    Camera {
        id: camera

        focus {
            focusMode: CameraFocus.FocusContinuous
            focusPointMode: CameraFocus.FocusPointAuto
        }

//        imageProcessing.whiteBalanceMode: CameraImageProcessing.WhiteBalanceAuto

//        exposure {
//            exposureCompensation: -1.0
//            exposureMode:  Camera.ExposureAuto
//        }

//        flash.mode: Camera.FlashOff
//        captureMode: Camera.CaptureStillImage

//        focus {
//            focusMode: Camera.FocusMacro
//            focusPointMode: Camera.FocusPointCenter
////            customFocusPoint: Qt.point(0.2, 0.2) // Focus relative to top-left corner
//        }

//        imageCapture {
//            onImageCaptured: {
//                imageToDecode.source = preview
//                decoder.decodeImageQML(imageToDecode)
//            }
//        }

//        onLockStatusChanged: {
//            console.log("STATUS", lockStatus);
//            if (lockStatus == Camera.Unlocked) {
//                searchAndLock();
//            }
//        }

//        Component.onCompleted: {
//            searchAndLock();
//            console.log("FOCUS_AUTO", camera.focus.isFocusModeSupported(Camera.FocusAuto));
//            console.log("FOCUS_AREA_FOCUSED", camera.focus.isFocusModeSupported(Camera.FocusAreaFocused));
//            analyzer.source = camera
//        }
    }

    BarcodeDecodeFilter {
        id: decodeFilter
        source: camera
//        onFinished: {

//        }
    }

    VideoOutput {
        id: viewfinder
        source: camera
        fillMode: VideoOutput.Stretch
        autoOrientation: true
        anchors.fill: parent
        filters: [ zxingFilter ]
//        Rectangle {
//            id: captureZone
//            border {
//                width: 2
//                color: status == Camera.FocusAreaFocused ? "green" : "white"
//            }
//            color: "transparent"
//            width: parent.width * 0.5
//            height: parent.width * 0.5
//            anchors.centerIn: parent
//        }

//        focus: visible
        Repeater {
            model: camera.focus.focusZones

            Rectangle {
                border {
                  width: 2
                  color: status == Camera.FocusAreaFocused ? "green" : "white"
                }
                color: "transparent"

                // Map from the relative, normalized frame coordinates
                //              property variant mappedRect:
                //                  viewfinder.mapNormalizedRectToItem(area);

                //              x: mappedRect.x
                //              y: mappedRect.y
                width: parent.width * 0.5
                height: parent.width * 0.5
                anchors.centerIn: parent
            }
        }
    }

    QZXingFilter {
        id: zxingFilter
        captureRect: {
            viewfinder.contentRect
            viewfinder.sourceRect
            return viewfinder.mapRectToSource(viewfinder.mapNormalizedPointToItem(
                                                  Qt.rect(0.25, 0.25, 0.5, 0.5)))
        }
        decoder {
            onTagFound: {
                console.log(tag + " | " + decoder.foundedFormat() + " | " + decoder.charSet());
            }
            tryHarder: false
        }

        property int framesDecoded: 0
        property real timePerFrameDecode: 0

        onDecodingFinished:
        {
           timePerFrameDecode = (decodeTime + framesDecoded * timePerFrameDecode) / (framesDecoded + 1);
           framesDecoded++;
           console.log("frame finished: " + succeeded, decodeTime, timePerFrameDecode, framesDecoded);
        }
    }

    Image {
        id: imageToDecode
        visible: false
    }

//    QZXing {
//        id: decoder
//        onTagFound: {
//            console.log("Tag found")
//        }
//        onDecodingFinished: {
//            if (!succeeded) {
//                camera.searchAndLock()
//            }
//        }
//    }

    FrameAnalyzer {
        id: analyzer
//        source: camera

//        onTagFound {

//        }
    }

//    Timer {
//        repeat: true
//        interval: 1000
//        running: camera.imageCapture.ready
//        onTriggered: camera.imageCapture.capture()
//    }
}
