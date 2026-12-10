编写文档指南
=================

本节讲述了如何编写文档的说明，若存在编写 docs 文档但不知如何编写的问题，建议强烈阅读本节内容。

.. note::

    本节内容仅为编写文档的说明，若希望了解如何使用 Sphinx 生成文档，请阅读 `Sphinx 官方文档 <https://www.sphinx-doc.org/en/master/>`_ 。


关于文档
------------------

欢迎各方大佬和使用者批评和指正文档的错误，若对于某节内容的表述存在问题或不当，可以通过以下方式以改进文档：

1. Fork Tiny.cpp 的 docs 分支以修改文档里的内容，最后进行 Pull Request 合并操作。简化操作流程如下： ``Fork -> 修改 -> 请求合并`` .

2. 直接在 Github 上编辑页面最后请求合并。


前提：需要遵循 `格式说明 <#id4>`_ 一节来修改或编辑文档。



格式说明
----------------

由于 `reStructuredText` 格式与 `Markdown` 格式均有所不同，这里将简要展示两种格式的编写方式以供参考。

**请多留意特别醒目的部分及其粗体字内容，以便于因不必要的格式问题而被驳回。**


段落
~~~~~~~~~~~~~~~~

两种格式的段落均由一个或多个连续的文本行组成， **段落之间必须有一个空行**。

.. code-block:: reStructuredText

    这是一个段落。

    这是另一个段落。

    假如你是这么写段落，
    那么另一个段落将不会换行。

**预览**

这是一个段落。

这是另一个段落。

假如你是这么写段落，
那么另一个段落将不会换行。

水平线
~~~~~~~~~~~~~~~~

reStructuredText 仅需要使用 **超过 4 个及以上** 的 ``-`` 或 ``^`` 即可。

.. code-block:: reStructuredText

    ----

    ^^^^     

Markdown **支持 3 个及以上** 的 ``-`` ， ``_`` （下划线）， ``*`` ， **符号之间也能插入空格。**

.. code-block:: markdown

    ---

    - - -

    ***

    * * *

    ___

    _ _ _


**预览**

----

列表
~~~~~~~~~~~~~~~~

此节只讲无序列表与有序列表的使用方式及两种格式之间的使用差别。

.. note::

    两者之间虽然语法相同，但结构有所不同。建议仔细对比两种格式在写法上的区别。


**reStructuredText**

**无序列表：** 使用项目符号做前缀，每一条项目跟在后面。项目符号可以使用 ``*``, ``+`` 或 ``-`` 。

**有序列表：** 可以使用数字、字母或罗马数字为前缀， **编号不会自动推导下一编号。** 但 **使用 ``#`` 符号可以让之后的编号自动推导。**

.. code-block:: reStructuredText

   无序列表: 

   - FOO1
       
       + bar1
       
          * foobar1
          * foobar2
       + bar2 
   - FOO2
   
       - bar1
       - bar2 
   - FOO3

   有序列表：

   1. FOO1

       i. bar1
       ii. bar2
       #. bar3
       #. bar4
   #. FOO2
   
       #. bar1
       #. bar2
   #. FOO3


**Markdown**

与 reStructuredText 语法不同的地方在于： 

1. 使用有序列表时， **只能使用数字！**
2. Markdown 可以频繁使用 ``1.`` 以自动推导下一编号，无需自行手动编号。
3. Markdown 可以从 ``0.`` 开始编号， **但仅支持在第一层（无任何缩进的情况下）编号。**

.. code-block:: markdown

   无序列表: 

   - FOO1
       + bar1
          * foobar1
          * foobar2
       + bar2 
   - FOO2
       * bar1
       * bar2 
   - FOO3

   有序列表：

   1. FOO1
      1. bar1
      1. bar2 
   2. FOO2
      1. bar1
      1. bar2
   3. FOO3

**预览**

无序列表: 

- FOO1
    
    + bar1
    
        * foobar1
        * foobar2
    + bar2 
- FOO2

    - bar1
    - bar2 
- FOO3

有序列表：

1. FOO1

    i. bar1
    ii. bar2
    #. bar3
    #. bar4
#. FOO2

    #. bar1
    #. bar2
#. FOO3


尽管随意使用上述提到的所有项目符号，渲染时依旧不会受到影响！如下：
    
- FOO1
    
    * bar1

        Here are some steps...

        1. foobar1
           
           Here is a text...

        #. foobar2

    #. bar2 

- FOO2

    #. bar1
      
      **WHAT A FU*K!!!**

    + bar2
    + bar3

    I. bar4
    II. bar5 
- FOO3

标题
~~~~~~~~~~~~~~~~

**reStructuredText**

标题由文字下方（可再加一行上方）的装饰符构成，符号从高到低的顺序分别为：``=``、``-``、``~``、``^``、``"``、``'`` 。

.. warning::

    为了更好地展示标题的层级关系，建议在编写文档时 **使用不同的符号来表示不同的标题等级** ，同时注意：

    1. **装饰符的个数尽量保持一致！**
    2. **装饰符的个数不能少于标题内容的字符个数！**

.. code-block:: reStructuredText
    
    一级标题
    ===========

    二级标题
    ---------

    三级标题
    ~~~~~~~~~

    四级标题
    ^^^^^^^^^

    五级标题
    """""""""

    六级标题
    '''''''''
    
**Markdown**

Markdown 则根据 ``#`` 的数量来确定标题的等级，数量越多，标题等级越低，**至多使用六个**。

.. code-block:: markdown
    
    # 一级标题

    ## 二级标题

    ### 三级标题

    #### 四级标题

    ##### 五级标题

    ###### 六级标题


行内标记
~~~~~~~~~~~~~~~~

请按照如下表格进行分别对照：

.. list-table:: 常用标记
   :header-rows: 1

   * - 名称
     - reStructuredText
     - Markdown
   * - *斜体*
     - ``*Text*``
     - ``*Text*``
   * - **粗体**
     - ``**Text**``
     - ``**Text**``
   * - ``字面量 / 代码``
     - ````Text````
     - ```Text```

下表为 reStructuredText 与 Markdown 格式的额外标记对照。

.. note::

    由于 reStructuredText 与 Markdown 格式的标记不同，若希望在两种格式中都能渲染相应的效果， **请使用两种格式都支持的标记。**

.. list-table:: 额外标记
   :header-rows: 1

   * - 名称
     - reStructuredText
     - Markdown
     - 预览
   * - 上标
     - ``:sup:`Text```
     - ``<sup>Text</sup>``
     - Text :sup:`sup`
   * - 下标
     - ``:sub:`Text```
     - ``<sub>Text</sub>``
     - Text :sub:`sub`
   * - 键盘
     - ``:kbd:`Text```
     - ``<kbd>Text</kbd>``
     - Text :kbd:`key`
   * - 数学公式
     - ``:math:`Text```
     - ``<span class="math">Text</span>``
     - Text :math:`math`

.. warning::

    下表为不允许使用的行内标记。仅罗列部分本不支持的格式。

    对于 Markdown 格式，使用 HTML 标签可以渲染相应的效果。

    对于 reStructuredText 格式， **即使使用 HTML 标签，也无法渲染相应的效果。**


.. list-table:: 不支持的标记
   :header-rows: 1

   * - 名称
     - reStructuredText
     - Markdown
   * - 下划线
     - 不支持
     - ``<u>Text</u>``
   * - 删除线
     - 不支持
     - ``<del>Text</del>``
   * - 文字颜色
     - 不支持
     - ``<span style="color: red;">Text</span>``

醒目块（警告块）
~~~~~~~~~~~~~~~~

**reStructuredText**

reStructuredText 提供了一些类型，如

- attention
- caution
- danger
- error
- hint
- important
- note
- tip
- warning

.. code-block:: reStructuredText

    .. warning::
        DO NOT WRITE MEANINGLESS WARNING!!!


**Markdown**

Markdown 本身没有警告的功能，因此为了更好地在 Read the docs 页面中渲染，请使用如下示例格式：

.. code-block:: markdown

    :::{warning}
    DO NOT WRITE MEANINGLESS WARNING!!!
    :::

其中的 ``warning`` 可以替换为其它 reStructuredText 支持的警告类型。

**预览**

.. warning::
    DO NOT WRITE MEANINGLESS WARNING!!!


代码块
~~~~~~~~~~~~~~~~

可指定编程语言以支持语法高亮的作用，同时也便于开发者复制代码以调试程序。

**reStructuredText**

.. code-block:: reStructuredText

    .. code-block:: <Any programme language>

        Here is the code...

        ....


**Markdown**

.. code-block:: markdown

    ```<Any programme language>
    Here is the code...

    ...

    ```

**预览**

.. code-block:: text

    Here is the code...

    ....

.. _writtingGuidance_Hyperlink:

超链接
~~~~~~~~~~~~~~~~

.. warning::

    引用超链接时，请遵循以下规则：

    1. 不随意引用非法链接或来历不明的链接；
    2. 不引用与本文或本节毫无关系的链接；
    3. 不引用不安全的链接以及执行潜藏的恶意脚本。

**reStructuredText**

reStructuredText 里的超链接支持引用外部 URL 链接、本站点里的任意文档、本章节里的任意位置。

外部链接：

- 可直接写入 URL 以作为链接。
- 若要使用自定义文本（alter）来替代外部链接，使用 ```alter text <URL>`_``。注意结尾的 ``_`` 不要漏！

内部链接：

- 基本的结构为：``:<doc | ref>:`<...>```
- 引用其它文档，使用 ``:doc:`` 标记；引用任意文档里某个章节的位置，使用 ``:ref:`` 标记。
- 定义内部标签
    - 在任意文档里的某一章节的任意位置插入一行内容，其中的 ``<LABEL>`` 可替换为任何名字。具体写法如下：
    - ``.. _<LABEL>:``


.. code-block:: restructuredtext

    .. _hyperlink:

    引用外部链接
    ^^^^^^^^^^^^^^^^^^

    https://example.com

    `example <https://example.com>`_

    引用本文档
    ^^^^^^^^^^^^^^^^^^

    :doc:`index`

    :doc:`回到首页 <index>`

    .. _reference:

    引用章节内容
    ^^^^^^^^^^^^^^^^^^

    :ref:`hyperlink`

    :ref:`点击将跳转到【引用本章节内容】一节 <reference>`


.. note:: 

    使用 ``:ref:`` 标记引用时， **请确保整个文档里已经定义了标签名以跳转相应的位置。**

    在上述的例子里，若点击了指定标签名为 ``hyperlink`` 的超链接，将会跳转到 ``引用外部链接`` 的子标题。

    其中，示例中的标签名 ``hyperlink`` 可以更改为其它任何名字。



**Markdown**

Markdown 同样也支持 reStructuredText 格式的特性，但在写法上与标准的 Markdown 存在差异。以下是总结：

外部链接

- 在本站点下同样支持直接插入 URL 作为链接， **但其它使用同样模板的站点不一定支持！**
- 可直接使用标准的 Markdown 格式 ``[alter text](<URL>)`` 来表示外部链接。

内部链接

- 基本的结构为：``{<doc | ref}`<...>```
- 引用其它文档，使用 ``{doc}`` 标记；引用任意文档里某个章节的位置，使用 ``{ref}`` 标记。
- 定义内部标签
    - 在任意文档里的某一章节的任意位置插入一行内容，其中的 ``<LABEL>`` 可替换为任何名字。具体写法如下：
    - ``(<LABEL>)=``

.. code-block:: markdown

    (hyperlink)=
    ###### 引用外部链接

    https://example.com

    [example](https://example.com)

    ###### 引用本文档

    {doc}`/index`

    {doc}`回到首页 </index>`

    (reference)=
    ###### 引用章节内容

    {ref}`hyperlink`

    {ref}`点击将跳转到【引用章节内容】一节 <reference>`


**预览**

.. _hyperlink:

引用外部链接
^^^^^^^^^^^^^^^^^^

https://example.com

`example <https://example.com>`_

引用本文档
^^^^^^^^^^^^^^^^^^

:doc:`index`

:doc:`回到首页 <index>`

.. _reference:

引用章节内容
^^^^^^^^^^^^^^^^^^

:ref:`hyperlink`

:ref:`点击将跳转到【引用章节内容】一节 <reference>`

图片
~~~~~~~~~~~~~~~~

.. warning::

    在引用图片链接时，请遵循与 :ref:`超链接 <writtingGuidance_Hyperlink>` 同等的规则。

**reStructuredText**

.. code-block:: restructuredtext

    .. image:: https://via.placeholder.com/600x400@2x.webp

    
    .. image:: https://via.placeholder.com/600x400@2x.webp
        :alt: 600x400 image
        :width: 300
        :height: 200


**Markdown**

.. code-block:: markdown

    ![image](https://via.placeholder.com/600x400@2x.webp)

    <img src="https://via.placeholder.com/600x400@2x.webp" alt="600x400 image" width=300 height=200 />

**预览**

.. image:: https://via.placeholder.com/600x400@2x.webp
   :alt: 600x400 image
   :width: 300
   :height: 200



参考引用
----------------

- `Learn ReStructedText <https://learn-rst.readthedocs.io/>`_
- `ReStructedText Tutorial <https://rst-tutorial.readthedocs.io/>`_

