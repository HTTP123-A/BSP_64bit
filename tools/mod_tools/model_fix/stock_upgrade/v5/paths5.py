"""v4 paths: work dir / overlay / report tag switchable by env (parallel experiments): SU_WORK (default _work5), SU_OVL (overlay_v5), SU_TAG (v4)"""
import os
R = 'D:/BSP_work/vehtex/'
TAG = os.environ.get('SU_TAG', 'v5')
WORK = R + os.environ.get('SU_WORK', '_work5') + '/'
OVL = R + os.environ.get('SU_OVL', 'overlay_v5') + '/'
T4 = os.path.dirname(os.path.abspath(__file__)) + '/'
def merged(cfg):
    """cfg keys v2 < v3 < v4 < v5 (the last one overrides)"""
    return {**cfg.get('v2', {}), **cfg.get('v3', {}), **cfg.get('v4', {}), **cfg.get('v5', {})}
