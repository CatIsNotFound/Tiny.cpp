.. Tiny.cpp documentation master file, created by
   sphinx-quickstart on Sun Dec  6 23:06:53 2026.
   You can adapt this file completely to your liking, but it should at least
   contain the root `toctree` directive.

Tiny.cpp 文档
======================

.. image:: https://img.shields.io/badge/C++-11-blue.svg
   :alt: C++11

.. image:: https://img.shields.io/github/license/CatIsNotFound/Tiny.cpp
   :alt: License

.. image:: https://img.shields.io/github/release/CatIsNotFound/Tiny.cpp
   :alt: Release

.. image:: https://github.com/CatIsNotFound/Tiny.cpp/workflows/Build/badge.svg
   :alt: Workflow

一个极度微小、极度轻量、简单易用的基础库。
 

主要特点
------------------

- 模块化架构，可复用 `src` 目录下的任一模块，无需额外繁杂配置；
- 不强制依赖任何第三方库，仅使用跨平台架构设计；
- 简单易用，采用现代 C++ 标准（最低支持 C++11 标准）

开始
------------------

如果没有安装 Tiny.cpp， 建议阅读：:doc:`md/quickstart/1_installation`.

已经安装 Tiny.cpp？ 那么请阅读：:doc:`rst/quickstart/3_starter`.



关于此文档
------------------

此项目文档采用 Sphinx 生成，使用 `reStructuredText` 和 `Markdown` 格式来编写文档，使用 `Read The Docs` 作为主题。

若希望帮助我们改进文档，请先阅读 :doc:`writting_guidance`  章节，了解如何编写文档。

.. note::

   本项目文档除简体中文以外，其余部分语言均为 AI 生成。若阅读文档过程中存在问题，请直接提交 `issue <https://github.com/CatIsNotFound/Tiny.cpp/issues/new>`_ 以便改进文档。


许可证说明
------------------

Tiny.cpp 采用 MIT 许可证许可协议，您可以在 :doc:`许可证 <license>` 文件或其它任一头文件或源文件中查看详细信息。
   
.. toctree::
   :maxdepth: 1
   :glob:
   :hidden:
   :caption: 文档说明

   *

.. toctree::
   :maxdepth: 2
   :glob:
   :hidden:
   :caption: 快速开始

   md/quickstart/*
   rst/quickstart/*

.. toctree::
   :maxdepth: 2
   :glob:
   :hidden:
   :caption: 示例

   rst/demos/1_intro
   rst/demos/assets/*


.. toctree::
   :maxdepth: 2
   :glob:
   :hidden:
   :caption: 疑难解答

   md/problems/*


   