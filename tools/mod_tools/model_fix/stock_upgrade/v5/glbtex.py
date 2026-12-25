"""extract the basecolor jpeg of a Tripo GLB -> png: python glbtex.py in.glb out.png"""
import sys, json, struct, io
from PIL import Image
d = open(sys.argv[1], 'rb').read(); n = struct.unpack_from('<I', d, 12)[0]; j = json.loads(d[20:20 + n]); b0 = 20 + n + 8
bv = j['bufferViews'][j['images'][0]['bufferView']]; im = Image.open(io.BytesIO(d[b0 + bv.get('byteOffset', 0): b0 + bv.get('byteOffset', 0) + bv['byteLength']])).convert('RGB')
im.save(sys.argv[2]); print(sys.argv[2], im.size)
