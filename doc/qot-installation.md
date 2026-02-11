
## 基础环境

Python：3.10

pip: >= 19.3

OS: CentOS 7, Ubuntu 20.04

CPU/Memory: recommended minimum requirement is 8C16G.

## 源码安装

1. 下载源码并设置基础运行环境
```sh
git clone https://github.com/qot/secretflow-qot.git
cd secretflow-qot
```
编译源代码获得libqot_client.so，将安装包中的文件解压至指定目录，切换目录至为yacl库主目录。

2. 安装secretflow-qot

```sh
bazelisk build //yacl/kernel/algorithms:base_ot_test
bazelisk build //yacl/kernel/algorithms:softspoken_ote_test
bazelisk build //yacl/kernel/algorithms:silent_vole_test
```

## 快速开始
切换目录:
```sh
cd /安装目录/yacl-main/bazel-bin/yac1/kernel/algorithms
```
放置配置文件并按照实际情况修改信息。
执行命令:
```sh
./base_ot_test
./softspoken_ote_test
./slient_vole_test。
```
查看屏幕日志:均显示PASSED。表示成功。
