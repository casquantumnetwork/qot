
# qot_client_interface动态库相关API

**目录 (Table of Contents)**
# 简要说明
SDK的应用程序接口(API)将以API头文件+动态库的形式提供给应用开发。目前提供linux平台下x86结构的动态库。应用程序通过与库文件及预定义的头文件联编后即可实现对API的调用。支持C++语言编程。
应用程序接口(API)头文件及链接库定义如下：
头文件：
qot_client_interface.h:描述应用程序接口(API)原型
 链接库：
动态库：libqot_client_interface.so
静态库：libqot_client_interface.a
注意依赖库的链接，目前依赖libqot_client.so。
# API说明
## QotClientInterface::Send
功能：
数据提供方调用（ALICE方调用）。

函数原型:
    void Send(const std::shared_ptr<link::Context> &ctx,             absl::Span<std::array<Block, 2>> send_blocks) ;

参数说明:
- ctx：输入参数，link::Context类型的智能指针。
- send_blocks：输出参数，提供的数据（函数内部随机生成）。

返回值说明:
- 无

注意事项：
该接口内部会使用配置文件qot_client_config_a.xml或者qot_client_config.xml。
该配置文件须放置于运行程序的所在运行目录，配置文件寻找顺序：先寻找qot_client_config_a.xml，若未找到，则继续寻找qot_client_config.xml。

**备注**：若函数执行失败，会通过YACL_THROW 抛出异常。 另：send_blocks.size（）≤ 512;

## QotClientInterface::Recv
功能：
数据接收方调用（BOB方调用）。

函数原型:
void Recv(const std::shared_ptr<link::Context> &ctx,const dynamic_bitset<uint128_t> &choices,absl::Span<Block> recv_blocks);

参数说明:
- ctx：输入参数，link::Context类型的智能指针。
- choices：输入参数，选择比特。
- recv_blocks：输出参数，选择的数据。

返回值说明:
- 无

注意事项：
该接口内部会使用配置文件qot_client_config_b.xml或者qot_client_config.xml。
该配置文件须放置于运行程序的所在运行目录，配置文件寻找顺序：先寻找qot_client_config_b.xml，若未找到，则继续寻找qot_client_config.xml。

**备注**：若函数执行失败，会通过YACL_THROW 抛出异常。另：choices.size（）≤ 512;

## 配置文件说明

    <?xml version="1.0" encoding="utf-8" ?>
    <QOT_CLIENT_CONFIG version="1.0">
        <QOT_SERVER_IP>1.1.1.1</QOT_SERVER_IP>
        <QOT_SERVER_PORT>9001</QOT_SERVER_PORT>
        <QOT_SERVER_ID>1</QOT_SERVER_ID>
    </QOT_CLIENT_CONFIG>

### 配置项说明
| 配置项| 说明 |
|------|------|
| QOT_SERVER_IP  | 配置QOT服务端的连接IP |
| QOT_SERVER_PORT|  配置QOT服务端的连接端口号 |
| QOT_SERVER_ID |  配置QOT服务端的ID |

配置文件使用说明：
1、正常运行：对于同一个进程（同一个程序）应该使用同一份配置文件，即：若一个进程需要同时调用Send或者Recv函数时，推荐使用qot_client_config.xml。
2、涉及到测试时：对于base_ot_test或者其他测试时，Send和Recv会在同一个线程内被调用，这时推荐使用qot_client_config_a.xml和qot_client_config_b.xml。
