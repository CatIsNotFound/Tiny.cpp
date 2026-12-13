read
================================

read 命令用于输出或查看指定文件里的内容。与 UNIX 系统中的 ``cat`` 命令类似。

用法帮助
------------------------------

**语法**

.. code::

    read <path> ...

**选项**

===========================================   ================  ============================================================================================================================
长选项                                         值                功能
===========================================   ================  ============================================================================================================================
``--file``, ``-f``                             ``<PATH>``        指定文件路径
``--line``, ``-n``                                               读取文件时显示行号
``--offset``, ``-o`` ``-s``                    ``[n]``           跳过 ``n`` 行后开始输出
``--limit``, ``-c`` ``-l``                     ``[n]``           只读取 ``n`` 行内容
``--offset-bytes``, ``-O`` ``-S``              ``[n]``           跳过 ``n`` 个字节后开始输出
``--limit-bytes``, ``-C`` ``-L``               ``[n]``           只读取 ``n`` 个字节的内容
``--no-empty-line``, ``-N``                                      输出内容时不输出空行
``--help``, ``-?`` ``-h``                                        显示帮助信息
``--version``, ``-v``                                            显示版本信息
===========================================   ================  ============================================================================================================================


示例用法
------------------------------

以 ``sample.txt`` 文本文档为例。

.. code::

    Lorem Ipsum

    Neque porro quisquam est qui dolorem ipsum quia dolor sit amet, consectetur, adipisci velit...

    Lorem ipsum dolor sit amet, consectetur adipiscing elit. Ut malesuada felis massa, id tincidunt ante maximus vel. Integer eget aliquet quam, sit amet varius quam. Suspendisse a vestibulum arcu. Aenean sed metus ipsum. Nunc a lacus est. Suspendisse aliquet eros in est venenatis gravida. Morbi vitae augue dapibus nulla tempus semper. Sed ac interdum sapien. Pellentesque eu risus dui. Vestibulum viverra lacus eget massa faucibus pulvinar. Aliquam luctus magna sed gravida commodo. Sed diam ipsum, interdum id ligula nec, laoreet pharetra ipsum.

    Vivamus sit amet dui ligula. Phasellus cursus eros non dolor dictum, id hendrerit nunc vehicula. Nam rhoncus sollicitudin posuere. Duis ac vestibulum nibh. Nulla varius convallis faucibus. Aliquam quis rhoncus nisl. Sed iaculis, tellus quis luctus interdum, tellus mi commodo purus, sed congue orci sapien ut lacus. Mauris lacus ex, rutrum non velit at, laoreet vehicula odio. Sed urna arcu, vehicula quis pellentesque pharetra, lacinia eu est. Ut in feugiat nibh. Vivamus sed pharetra nulla. Vivamus tristique lorem a fringilla tincidunt. Aenean fringilla est sit amet rutrum fermentum.

    Suspendisse elementum scelerisque ipsum, quis varius magna tincidunt et. Sed vitae elit a nunc tincidunt viverra. Aenean ut augue quis elit ultricies condimentum quis sit amet purus. Cras tempus orci ipsum, nec eleifend erat suscipit in. Vivamus elementum volutpat risus, id tempus sapien luctus sed. Vestibulum non facilisis neque. Nunc varius vestibulum tellus. Etiam sodales urna vulputate blandit imperdiet. Aenean non urna odio. Aliquam consequat magna lacus, at ornare tellus congue malesuada. Mauris sit amet neque ut ipsum ultrices pretium. Vestibulum pretium nibh orci, non pharetra augue venenatis nec.

    Praesent gravida odio libero. Curabitur pretium, odio quis sodales tristique, odio justo scelerisque leo, at elementum mi libero eu massa. Praesent laoreet quam in leo molestie commodo. Praesent hendrerit iaculis rutrum. Nunc mattis, velit at tristique convallis, ex neque feugiat massa, eget finibus arcu orci at tellus. Ut nec euismod nunc. Sed auctor elementum tristique. Nullam facilisis tincidunt dolor eget pulvinar. Aliquam nec porttitor ante. Nulla mattis massa arcu, a mattis urna pulvinar eu. Curabitur viverra porttitor urna, viverra ornare justo sollicitudin vel. Mauris vestibulum iaculis euismod. Sed faucibus auctor rhoncus.

    Maecenas ornare mauris in ex fermentum scelerisque. Mauris faucibus diam dui, nec iaculis elit lacinia id. Phasellus ultrices sagittis lacus, quis rhoncus nulla lobortis quis. Etiam vitae sapien venenatis, laoreet dui vel, ullamcorper libero. Sed ut dolor a est faucibus pharetra. Nulla sed porta eros. Praesent facilisis tempus lorem commodo dignissim. Maecenas dignissim metus vel metus facilisis convallis. Curabitur tristique rutrum tellus. Vivamus faucibus congue accumsan. Maecenas dictum sit amet tortor in tempor. In hac habitasse platea dictumst. Ut pharetra ex at nibh sodales ultricies. Fusce mollis consequat efficitur. Proin consectetur tristique est, eu condimentum nulla sagittis sed.


1. 仅查看前 4 行文件内容，并输出行号

    .. code:: bash

        read sample.txt -N -c 4

    .. code::

        1 | Lorem Ipsum
        2 | 
        3 | Neque porro quisquam est qui dolorem ipsum quia dolor sit amet, consectetur, adipisci velit...
        4 | 


2. 跳过前113个字节并输出200个字节的内容

    .. code:: bash

        read sample.txt -S113 -L200

    .. code::

        Lorem ipsum dolor sit amet, consectetur adipiscing elit. Ut malesuada felis massa, id tincidunt ante maximus vel. Integer eget aliquet quam, sit amet varius quam. Suspendisse a vestibulum arcu. Aenean sed metus ipsum. Nunc a lacus est. Suspendisse aliquet eros in est venenatis gravida. Morbi vitae augue dapibus nulla tempus semper. Sed ac interdum sapien. Pellentesque eu risus dui. Vestibulum viverra lacus eget massa faucibus pulvinar. Aliquam luctus magna sed gravida commodo. Sed diam ipsum, interdum id ligula nec, laoreet pharetra ipsum.
