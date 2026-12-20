"""bsptool dash: markdown -> html and the page from collected data (no game, no ssh)."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import bspdash as D   # noqa: E402


def test_md_to_html():
    h = D.md_to_html('\ufeff# Title\n\nKết luận: **ĐẠT** `x<y`\n\n| A | B |\n|---|---|\n| 1 | [r](C:\\a\\b.md) |\n\n- one\n- two\n')
    assert '<h3>Title</h3>' in h and '<b>ĐẠT</b>' in h and '<code>x&lt;y</code>' in h
    assert '<table><tr><th>A</th><th>B</th></tr><tr><td>1</td><td><a href="file:///C:/a/b.md">r</a></td></tr></table>' in h
    assert '<ul><li>one</li><li>two</li></ul>' in h.replace('\n', '')


def test_render_page():
    m = {'game': 'G', 'running': False, 'lock': None, 'dll': 'A' * 32, 'host': None,
         'status': {'time': 't', 'state_name': 'menu', 'exception': {'count': 2, 'code': 'C0000005'}},
         'packages': {'P1': 'INSTALLED', 'P2': 'partial 1/2'}, 'records': {'P1': {'installed_at': '2026-12-08 01:00'}}}
    data = {'time': 'now', 'errors': ['laptop: ssh failed'], 'machines': {'main': m},
            'packages': [{'name': 'P1', 'status': 'CHUA THU', 'desc': 'd <b>', 'n': 1}, {'name': 'P2', 'status': 'S', 'desc': '', 'n': 2}],
            'verify': [{'package': 'P1', 'ok': True, 'problems': [], 'warns': []},
                       {'package': 'P2', 'ok': False, 'problems': ['x.lua: LuaCheck: bad'], 'warns': []}],
            'nightly': [{'name': 'nightly_x', 'age': '1 phut truoc', 'text': '# Night\n| a | b |\n|---|---|\n| 1 | 2 |'}],
            'runs': [{'name': 'r1', 'age': '2 gio truoc', 'head': 'Run 1', 'result': 'ok', 'report': 'C:\\r\\report.md'}],
            'ci': {'dir': 'ci/2026-12-08', 'reports': [{'name': 'report.md', 'age': '1', 'verdict': 'ĐẠT — 3 bước', 'text': '# CI'}]}}
    page = D.render(data)
    assert page.startswith('<!doctype html>') and page.rstrip().endswith('</html>')
    assert 'laptop: ssh failed' in page and 'exception' in page
    assert 'verify all: 1/2 goi co loi' in page and 'x.lua: LuaCheck: bad' in page
    assert 'd &lt;b&gt;' in page                          # descriptions are escaped
    assert 'nightly_x' in page and 'CI Ubuntu' in page and 'class=ok>ĐẠT' in page
