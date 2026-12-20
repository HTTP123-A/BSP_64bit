"""One spec, now, in its own process (09/12: main idle 10:36-11:10 while the watcher's pass ran DR1J/B6).

    py -3 pipeline_lane.py replace_all_b5_main.json

The spec leaves the inbox for inbox\\_lane\\ while it runs, so the watcher cannot take it too; it goes to done/ or
failed/ after, or back to the inbox when it is still 'waiting'. Own heartbeat file (heartbeat_lane.json): the
supervisor watches heartbeat.json of the watcher only. Main runs keep every gate (MAIN_ENABLED, MAIN_DLL_OK, idle,
AUTORUN_MAIN, snapshot): process() is the same code the watcher runs.
"""
import datetime
import os
import shutil
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import bsppipeline as P  # noqa: E402


def main(name):
    # 10/12: a full path (e.g. pipeline\inbox_main\x.json, a folder the watcher does not scan) is taken as is
    src = name if os.path.isabs(name) and os.path.isfile(name) else os.path.join(P.INBOX, os.path.basename(name))
    if not os.path.isfile(src):
        print(f'not in the inbox: {src}')
        return 2
    lane = os.path.join(P.INBOX, '_lane')
    os.makedirs(lane, exist_ok=True)
    p = os.path.join(lane, os.path.basename(src))
    shutil.move(src, p)
    P.HEARTBEAT = os.path.join(P.PIPE, 'heartbeat_lane.json')
    log = os.path.join(P.PIPE, 'lane.log')

    def say(t):
        line = f'{datetime.datetime.now():%Y-%m-%d %H:%M:%S} {t}'
        print(line, flush=True)
        with open(log, 'a', encoding='utf-8') as f:
            f.write(line + '\n')
    r = 'error'
    try:
        s = P.load_spec(p)
        say(f'lane: {os.path.basename(p)} start')
        r = P.process(s, False, say)
    finally:
        if os.path.isfile(p):
            if r in ('done', 'failed'):
                d = os.path.join(P.INBOX, 'done' if r == 'done' else 'failed')
                os.makedirs(d, exist_ok=True)
                shutil.move(p, os.path.join(d, f'{datetime.datetime.now():%Y%m%d_%H%M}_' + os.path.basename(p)))
            else:
                shutil.move(p, src)   # waiting / error: back to the watcher
        say(f'lane: {os.path.basename(src)} -> {r}')
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1]))
