#include <QLabel>
#include <QApplication>
#include <QString>
#include <iostream>
#include <queue>
#include <thread>
#include <chrono>
#include <cmath>
#include "rclcpp/rclcpp.hpp"
#include <algorithm>
#include <status_interfaces/msg/system_status.hpp>
#include <QTextCodec>   
#include <QFont>        
using namespace std::chrono_literals;
using SystemStatus = status_interfaces::msg::SystemStatus;

class SysPubNode:public rclcpp::Node
{
private:
    rclcpp::Subscription<SystemStatus>::SharedPtr subscriber_;
    QLabel *label_;

public:
    explicit SysPubNode(const std::string &node_name): Node(node_name)
    {
        label_ = new QLabel();
        subscriber_ = this->create_subscription<SystemStatus>("sys_status", 10, [this](const SystemStatus::SharedPtr msg) -> void{ 
            this->label_->setText(on_status_received(msg)); 
        });
        label_->setText(on_status_received(std::make_shared<SystemStatus>()));
        label_->show();
    }

    QString on_status_received(const SystemStatus::SharedPtr msg){

        // builtin_interfaces/Time stamp # 记录时间戳
        // string host_name #主机名字
        // float32 cpu_percent # CPU使用率
        // float32 memory_percent # 内存使用率
        // float32 memory_total # 内存总大小
        // float32 memory_available # 内存可用大小
        // float64 net_sent # 网络发送数据总量
        // float64 net_recv # 网络数据接收总量

        std::stringstream show_str;
        show_str << "===============状态可视化工具===============\n"
                 << "数 据 时 间:        \t" << msg->stamp.sec << "\ts\n"
                 << "主 机 名 称:       \t" << msg->host_name << "\t\n"
                 << "CPU使用率:      \t" << msg->cpu_percent << "\t%\n"
                 << "内存使用率:     \t" << msg->memory_percent << "\t%\n"
                 << "内存总大小:     \t" << msg->memory_total << "\tMB\n"
                 << "内存可用大小:    \t" << msg->memory_available << "\tMB\n"
                 << "网络发送数据总量:\t" << msg->net_sent << "\tMB\n"
                 << "网络数据接收总量:\t" << msg->net_recv << "\tMB\n"
                 << "==========================================";
        return QString::fromStdString(show_str.str());
    }
};


int main(int argc,char** argv){
    rclcpp::init(argc, argv);
    QApplication app(argc, argv);
    QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));
    QFont font("WenQuanYi Zen Hei", 14); // 文泉驿正黑
    app.setFont(font);
    auto sys_pub_node = std::make_shared<SysPubNode>("sys_pub");
    std::thread spin_thread([&]() -> void
        { rclcpp::spin(sys_pub_node); });
    spin_thread.detach();  // 这里如果不detach的话主线程会一直等待子线程运行完成造成阻塞
    app.exec(); // 执行应用

    rclcpp::shutdown();
    return 0;
}