
<div>
	<img src="https://img.shields.io/badge/License-Apache%202.0-blue.svg">
	<img src="https://img.shields.io/badge/C%2B%2B-17%2B-blue.svg">
	 <img src="https://img.shields.io/badge/tests-passing-green.svg">
</div>

 
现有基于离散对数/大数分解问题构造的OT协议不具备抗量子安全性，量子不经意传输 (QOT) 基于量子物理定律构造OT 协议，为隐私计算应用提供长效抗量子安全性。QOT系统主要由以下模块组成：

 - 应用层，基于QOT接口实现PSI、PIR等多种隐私计算场景或其他OT应用
 - 接口层，提供QOT接口，支持REST API、JAVA SDK、C动态库多种形式
 - 协议层，基于量子网络实现QOT协议交互
 - 设备层，提供协议底层量子能力支持

<div align="center">
    <img src="qot.svg">
</div>

本项目主要实现基于QOT接口完成隐语框架改造。

## 文档

- [SecretFlow]相关文档请参考该项目。
- [QOT]相关文档
  - [API文档](qot-api.md)


## 相关项目
- [SecretFlow](https://github.com/secretflow/secretflow/): 一个统一的框架，用于保护隐私的数据智能和机器学习
- [YACL](https://github.com/secretflow/yacl): 一个 C++ 库，包含SecretFlow代码所依赖的密码学、网络和io模块。

## 安装
请查阅[installation.md](qot-installation.md)

## 部署

服务端基于SecretFlow，部署请参考[secretflow-deployment.md](https://github.com/secretflow/secretflow/blob/main/docs/getting_started/deployment.md)

## 量子不经意传输及其应用

我们同样提供了关于量子不经意传输及其应用的论文，供研究学习使用。
请查阅 (http://www.jcr.cacrnet.org.cn/CN/10.13868/j.cnki.jcr.000817#4)


## 声明

非发布版本的SecretFlow-QOT禁止在任何生产环境中使用，因为可能存在漏洞、故障、功能不足、安全问题或其他问题。
