#include "FrameAnalyzer.h"
#include <QCamera>
#include <QVideoFrame>
#include <QZXing>

FrameAnalyzer::FrameAnalyzer() : Base(), m_source(), m_probe(), m_decoder(new QZXing()) {

}

QObject *FrameAnalyzer::source() const {
    return m_source;
}

void FrameAnalyzer::setSource(QObject *source) {
    m_source = source;
    QCamera *camera = qvariant_cast<QCamera*>(source->property("mediaObject"));
    if (m_probe.setSource(camera)) {
        connect(&m_probe, &QVideoProbe::videoFrameProbed, this, &FrameAnalyzer::processFrame);
        connect(m_decoder, &QZXing::tagFound, this, &FrameAnalyzer::onTagFound);
    } else {
        qDebug() << "Couln't set camera to C++ backend";
    }
}

void FrameAnalyzer::processFrame(QVideoFrame frame) {
    qDebug() << "FRAME PROCESSING " << frame.isValid();
    if (!frame.isValid()) return;
    if (frame.map(QAbstractVideoBuffer::ReadOnly)) {
        QVideoFrame::PixelFormat format = frame.pixelFormat();
        if (format == QVideoFrame::Format_YUV420P ||
                format == QVideoFrame::Format_NV12 ||
                format == QVideoFrame::Format_NV21) {
            QImage image(frame.bits(), frame.width(), frame.height(), frame.bytesPerLine(), QImage::Format_Grayscale8);
//            m_decoder->decodeImage(image);
        } else if (format == QVideoFrame::Format_BGR32) {
            QImage tmp(frame.bits(), frame.width(), frame.height(), frame.bytesPerLine(), QImage::Format_ARGB32);
            QImage image(tmp.convertToFormat(QImage::Format_Grayscale8));
//            m_decoder->decodeImage(image);
        }
        frame.unmap();
    }
}

void FrameAnalyzer::onTagFound(QString tag) {
    qWarning() << tag;
}
