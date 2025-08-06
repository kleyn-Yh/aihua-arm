#include "httpclient.h"
#include <QDebug>
#include <QMimeDatabase>
#include <QMimeType>

HttpClient::HttpClient(QObject *parent) : QObject(parent)
{
    manager = new QNetworkAccessManager(this);
    connect(manager, &QNetworkAccessManager::finished, this, &HttpClient::onReplyFinished);
}

QNetworkRequest HttpClient::createRequest(const QString &url, const QMap<QString, QString> &headers)
{
    QNetworkRequest request;
    request.setUrl(QUrl(url));

    // 设置默认头部
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("User-Agent", "Qt HttpClient");

    // 添加自定义头部
    for (auto it = headers.constBegin(); it != headers.constEnd(); ++it) {
        request.setRawHeader(it.key().toUtf8(), it.value().toUtf8());
    }

    return request;
}

void HttpClient::get(const QString &url, const QMap<QString, QString> &headers)
{
    QNetworkRequest request = createRequest(url, headers);
    manager->get(request);
}

void HttpClient::post(const QString &url, const QByteArray &data, const QMap<QString, QString> &headers)
{
    QNetworkRequest request = createRequest(url, headers);
    manager->post(request, data);
}

void HttpClient::put(const QString &url, const QByteArray &data, const QMap<QString, QString> &headers)
{
    QNetworkRequest request = createRequest(url, headers);
    manager->put(request, data);
}

void HttpClient::deleteResource(const QString &url, const QMap<QString, QString> &headers)
{
    QNetworkRequest request = createRequest(url, headers);
    manager->deleteResource(request);
}

void HttpClient::postJson(const QString &url, const QJsonObject &json, const QMap<QString, QString> &headers)
{
    QByteArray data = QJsonDocument(json).toJson();
    post(url, data, headers);
}

void HttpClient::putJson(const QString &url, const QJsonObject &json, const QMap<QString, QString> &headers)
{
    QByteArray data = QJsonDocument(json).toJson();
    put(url, data, headers);
}

void HttpClient::sendPostRequest(const QString &url, const QString &filePath, const QString &labelNumber)
{
    QUrl requestUrl(url);
    QNetworkRequest request(requestUrl);

    // Prepare the file
    QFile *file = new QFile(filePath, this);
    if (file->open(QIODevice::ReadOnly))
    {
        QHttpPart filePart;
        filePart.setHeader(QNetworkRequest::ContentTypeHeader, "audio/wav");
        filePart.setHeader(QNetworkRequest::ContentDispositionHeader, QVariant("form-data; name=\"file\"; filename=\"f2.wav\""));
        filePart.setBody(file->readAll());

        // Create labelNumber parameter
        QHttpPart labelPart;
        labelPart.setHeader(QNetworkRequest::ContentDispositionHeader, QVariant("form-data; name=\"labelNumber\""));
        labelPart.setBody(labelNumber.toUtf8());

        // Create the multipart request body
        QHttpMultiPart *multiPart = new QHttpMultiPart(QHttpMultiPart::FormDataType);
        multiPart->append(filePart);
        multiPart->append(labelPart);

        // Send the request with a delay (simulate server response delay)
        QTimer::singleShot(1000, this, [this, request, multiPart]() {
            QNetworkReply *reply = manager->post(request, multiPart);

            // Cleanup after the request is finished
            connect(reply, &QNetworkReply::finished, this, [reply, multiPart]() {
                reply->deleteLater();  // Clean up QNetworkReply
                multiPart->deleteLater();  // Clean up QHttpMultiPart
            });
        });
    } else {
        qDebug() << "Failed to open file.";
    }
}

void HttpClient::onReplyFinished(QNetworkReply *reply)
{
    if (reply) {
        // 读取响应数据
        QByteArray response = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(response);
        // 检查是否是JSON响应
        if(doc.isObject())
        {
            QJsonObject jsonObj = doc.object();
            emit jsonResponseReceived(jsonObj);
        }
        reply->deleteLater();
    }
    else
    {
        qDebug() << "error:" << reply->errorString();
    }
}

