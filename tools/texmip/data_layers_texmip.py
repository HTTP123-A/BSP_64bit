r"""data_layers_texmip.py - the texmip layer as a data_layers.py layer object (scale_release_stage, B20.11b). To add it to the stage build:
    from data_layers_texmip import TexMip      # (this folder on sys.path, or copy the class)
    LAYERS.append(TexMip())                    # after every layer that writes models\textures (stock_upgrade, postwar_units), before 22 loc
apply = layer.py apply --stage STAGE (copies D:\BSP_work\b2011b\texmip\overlay; only files the overlay does not have yet), run_checks = layer.py
check --stage STAGE [--plant] (L1-L4 + check.py T1/T2 on its files). Env BSP_TEXMIP_SRC overrides the source folder, BSP_TEXMIP_REPO the tree."""
import os, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))


class TexMip:
    name, number = 'texmip', 32

    def tool(self):
        for r in [os.environ.get('BSP_TEXMIP_REPO'), os.environ.get('BSP_REPO'), os.path.dirname(os.path.dirname(HERE)), r'C:\BSP\w\shimmer']:
            p = os.path.join(r, 'tools', 'texmip', 'layer.py') if r else None
            if p and os.path.isfile(p): return p
        sys.exit('data_layers: no tools/texmip/layer.py (branch shimmer)')

    def _run(self, args):
        src = os.environ.get('BSP_TEXMIP_SRC')
        r = subprocess.run([sys.executable, '-B', self.tool()] + args + (['--src', src] if src else []), capture_output=True, text=True)
        return r.returncode, (r.stdout + r.stderr).strip()

    def apply(self):
        stage = os.environ['BSP_STAGE_OUT']; code, text = self._run(['apply', '--stage', stage])
        if code: sys.exit('data_layers: texmip failed:\n' + text[-2000:])
        print(text[-400:])

    def run_checks(self, plant):
        stage = os.environ['BSP_STAGE_OUT']; code, text = self._run(['check', '--stage', stage] + (['--plant'] if plant else []))
        print(text[-2000:])
        if code: print('FAIL layer 32 texmip'); return 1
        return 0
