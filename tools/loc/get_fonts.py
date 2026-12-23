"""get_fonts.py - downloads the Noto fonts the language atlases are drawn from (SIL Open Font License 1.1, see data/loc/OFL.txt and
THIRD_PARTY_NOTICES.md) into C:\\BSP\\BSP_Source\\assets\\loc_fonts\\download (outside git: 24 MB). Checks the SHA-256 of each file.
  python -B tools/loc/get_fonts.py [--to <folder>]      (already there with the right hash: not downloaded again)
"""
import argparse, hashlib, os, urllib.request

SOURCE = 'https://raw.githubusercontent.com/google/fonts/main/ofl/'
FILES = [   # (path in google/fonts, file name here, sha256)
    ('notosans/NotoSans%5Bwdth,wght%5D.ttf', 'NotoSans[wdth,wght].ttf', 'bfb7bb691513f12e734dc346c03a03f784912432d7e3fa8e56efcf906fe86b3d'),
    ('notosansjp/NotoSansJP%5Bwght%5D.ttf', 'NotoSansJP[wght].ttf', 'c2f3b4d463500a2ddcd3849cded1fceeb9fd6d1c32e6cbecd568453ba50fc68f'),
    ('notosanstc/NotoSansTC%5Bwght%5D.ttf', 'NotoSansTC[wght].ttf', '864727d210d54f2537bbe23b3a839436c3992af72de9322af5270897246bd44f'),
    ('notosansthai/NotoSansThai%5Bwdth%2Cwght%5D.ttf', 'NotoSansThai[wdth,wght].ttf', '5a1c559bb539583c8a1fd99d1c5b9491e5e14478c9cd2bd0970d5c3096cc9ef8'),
]


def sha(path):
    h = hashlib.sha256()
    with open(path, 'rb') as f:
        for b in iter(lambda: f.read(1 << 20), b''):
            h.update(b)
    return h.hexdigest()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--to', default=r'C:\BSP\BSP_Source\assets\loc_fonts\download')
    to = ap.parse_args().to
    os.makedirs(to, exist_ok=True)
    for url, name, want in FILES:
        path = os.path.join(to, name)
        if os.path.exists(path) and sha(path) == want:
            print('ok  ', name)
            continue
        urllib.request.urlretrieve(SOURCE + url, path + '.part')
        got = sha(path + '.part')
        if got != want:
            raise SystemExit('%s: sha256 %s, wanted %s (the upstream file changed: check it, then update FILES)' % (name, got, want))
        os.replace(path + '.part', path)
        print('got ', name)


if __name__ == '__main__':
    main()
