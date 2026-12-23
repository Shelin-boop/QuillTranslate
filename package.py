import hashlib
import json
import sys
import zipfile
from pathlib import Path

win = sys.platform == 'win32'
platform = 'Windows' if win else 'Linux'
plugin = next(Path('build').rglob('quilltranslate.dll' if win else 'quilltranslate.so'))
data = plugin.read_bytes()
entry = dict(path='plugins/' + plugin.name, size=len(data),
             sha256=hashlib.sha256(data).hexdigest(), executable=True)
manifest = dict(format=1, kind='addon', id='quilltranslate', name='QuillTranslate',
                author='QuillTranslate contributors', version='0.1.0', minApp='0.109.1',
                runtime='win64-qt6.12-msvc-r2' if win else 'u2404-qt6.12-r2',
                description='German and American English translation with local Ollama. RC1.',
                whatsNew=['Inspector and separate window, alternatives and meaning checks.'],
                files=[entry])
with zipfile.ZipFile(f'QuillTranslate-0.1.0-rc1-{platform}.qbpkg', 'w', zipfile.ZIP_DEFLATED) as z:
    z.writestr('manifest.json', json.dumps(manifest, indent=2))
    z.writestr('payload/' + entry['path'], data)
