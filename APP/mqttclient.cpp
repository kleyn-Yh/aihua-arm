#include "mqttclient.h"
#include <QDebug>

MqttClient::MqttClient(QObject *parent)
    : QObject(parent), mosq(nullptr)
{
    mosquitto_lib_init();
    mosq = mosquitto_new(nullptr, true, this);
}

MqttClient::~MqttClient()
{
    if (mosq)
    {
        mosquitto_destroy(mosq);
    }
    mosquitto_lib_cleanup();
}

void MqttClient::connectToBroker(const QString &host, int port, const QString &username, const QString &password)
{
    mosquitto_connect_callback_set(mosq, onConnect);
    mosquitto_disconnect_callback_set(mosq, disConnect);
    mosquitto_message_callback_set(mosq, onMessage);

    // 设置用户名和密码
    mosquitto_username_pw_set(mosq, username.toStdString().c_str(), password.toStdString().c_str());

    int rc = mosquitto_connect(mosq, host.toStdString().c_str(), port, 60);
    if (rc != MOSQ_ERR_SUCCESS)
    {
        qDebug() << "Error connecting to broker:" << rc;
        return;
    }

    mosquitto_loop_start(mosq);  // Start the loop in a separate thread
}

void MqttClient::disconnectFromBroker()
{
    mosquitto_disconnect(mosq);
    mosquitto_loop_stop(mosq, false);
    qDebug() << "Disconnected to MQTT broker.";
}

void MqttClient::subscribeToTopic(const QString &topic)
{
    int rc = mosquitto_subscribe(mosq, nullptr, topic.toStdString().c_str(), 0);
    if (rc != MOSQ_ERR_SUCCESS)
    {
        qDebug() << "Error subscribing to topic:" << mosquitto_strerror(rc);
    }
}

void MqttClient::publishToTopic(const QString &topic, const QJsonObject &jsonObj)
{
    // 将 JSON 对象转换为字节数组
    QJsonDocument jsonDoc(jsonObj);
    QByteArray jsonData = jsonDoc.toJson();
    // 格式化消息，添加 <N> 和 </N> 标签
    QByteArray message = "<N>" + jsonData + "</N>";

    int rc = mosquitto_publish(mosq, nullptr, topic.toStdString().c_str(),message.length(), message.toStdString().c_str(), 0, false);
    if(rc != MOSQ_ERR_SUCCESS)
    {
        qDebug() << "Failed to publish message:" << mosquitto_strerror(rc);
    }
}

void MqttClient::disConnect(struct mosquitto *mosq, void *obj, int rc)
{
    Q_UNUSED(mosq);
    QObject* qObj = static_cast<QObject*>(obj);
    MqttClient *client = qobject_cast<MqttClient*>(qObj);
    if (rc == MOSQ_ERR_CONN_LOST)
    {
        emit client->disConnect_sig();
    }
    else
    {
        qDebug() << "disConnection failed with error code:" << rc;
    }
}

void MqttClient::onConnect(struct mosquitto *mosq, void *obj, int rc)
{
    Q_UNUSED(mosq);
    QObject* qObj = static_cast<QObject*>(obj);
    MqttClient *client = qobject_cast<MqttClient*>(qObj);
    if (rc == MOSQ_ERR_SUCCESS)
    {
        emit client->onConnect_sig();
    }
    else
    {
        qDebug() << "Connection failed with error code:" << rc;
    }
}

void MqttClient::onMessage(struct mosquitto *mosq, void *obj, const struct mosquitto_message *message)
{
    Q_UNUSED(mosq);
    QObject* qObj = static_cast<QObject*>(obj);
    MqttClient *client = qobject_cast<MqttClient*>(qObj);
    if (client)
    {
        emit client->messageReceived_sig(QString::fromUtf8((char*)message->payload, message->payloadlen));
    }
}
