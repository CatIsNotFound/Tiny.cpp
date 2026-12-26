project = 'Tiny.cpp'
copyright = '2026, CatIsNotFound'
author = 'CatIsNotFound'
release = 'v1.0.0'

extensions = [
    "myst_parser",
    "sphinx_rtd_theme",
    "sphinx_copybutton",
    "sphinxcontrib.mermaid"
]

source_suffix = {
    ".rst": "restructuredtext",
    ".md": "markdown",
}

master_doc = 'index'
exclude_patterns = []

locale_dirs = ["locale/"]
gettext_compact = False

# 多语言支持：通过命令行 -D language='en' 切换
# 默认中文，构建英文版本时用: sphinx-build -b html source build -D language='en'
language = 'zh_CN'

html_show_sourcelink = False
html_copy_source = False
html_last_updated_fmt = '%Y-%m-%d %H:%M:%S'

myst_enable_extensions = [
    "colon_fence",
    "dollarmath",
    "linkify"
]

html_theme = "sphinx_rtd_theme"
html_context = {
    "display_github": True,
    "github_user": "CatIsNotFound",
    "github_repo": "Tiny.cpp",
    "github_version": "docs",
    "conf_py_path": "/source/",
}
