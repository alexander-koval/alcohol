#include "ScanManager.h"
#include "QZXing.h"

ScanManager::ScanManager(QObject *parent) : QObject(parent)
{

}

const QString &ScanManager::pdf417() const
{
    return m_pdf417;
}

void ScanManager::setPDF417(const QString &value)
{
    if (value != m_pdf417) {
        m_pdf417 = value;
        emit pdf417Changed(value);
    }
}

const QString &ScanManager::dataMatrix() const
{
    return m_dataMatrix;
}

void ScanManager::setDataMatrix(const QString &value)
{
    if (value != m_dataMatrix) {
        m_dataMatrix = value;
        emit dataMatrixChanged(value);
    }
}

const QString &ScanManager::qrCode() const
{
    return m_qrCode;
}

void ScanManager::setQRCode(const QString &value)
{
    if (value != m_qrCode) {
        m_qrCode = value;
        emit qrCodeChanged(value);
    }
}

void ScanManager::addTag(const QString &tag, const QString &format, const QString &charSet)
{
    if (format == QZXing::decoderFormatToString(QZXing::DecoderFormat::DecoderFormat_PDF_417)) {
        setPDF417(tag);
    } else if (format == QZXing::decoderFormatToString(QZXing::DecoderFormat::DecoderFormat_DATA_MATRIX)) {
        setDataMatrix(tag);
    } else if (format == QZXing::decoderFormatToString(QZXing::DecoderFormat::DecoderFormat_QR_CODE)) {
        setQRCode(tag);
    }
}
