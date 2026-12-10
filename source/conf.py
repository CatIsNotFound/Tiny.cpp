# Configuration file for the Sphinx documentation builder.
#
# For the full list of built-in configuration values, see the documentation:
# https://www.sphinx-doc.org/en/master/usage/configuration.html

# -- Project information -----------------------------------------------------
# https://www.sphinx-doc.org/en/master/usage/configuration.html#project-information

project = 'Tiny.cpp'
copyright = '2026, CatIsNotFound'
author = 'CatIsNotFound'
release = 'v1.0.0'

# -- General configuration ---------------------------------------------------
# https://www.sphinx-doc.org/en/master/usage/configuration.html#general-configuration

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

templates_path = ['_templates']
exclude_patterns = []

locale_dirs = ["locale/"]
gettext_compact = False
language = 'zh_CN'

html_show_sourcelink = False
html_copy_source = False
html_last_updated_fmt = '%Y-%m-%d %H:%M:%S'

myst_enable_extensions = [
    "colon_fence",        
    "dollarmath",
    "linkify"
]

# -- Options for HTML output -------------------------------------------------
# https://www.sphinx-doc.org/en/master/usage/configuration.html#options-for-html-output
import sphinx_rtd_theme
html_theme = "sphinx_rtd_theme"
html_theme_path = [sphinx_rtd_theme.get_html_theme_path()]
html_static_path = ['_static']
html_context = {
    "display_github": True,
    "github_user": "CatIsNotFound",
    "github_repo": "Tiny.cpp",
    "github_version": "docs",
    "conf_py_path": "/source/",
}

