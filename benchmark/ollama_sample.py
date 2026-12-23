"""Small repeatable spot check using the RC1 translation prompt and a local Ollama."""
import http.client
import json
import sys
from run import tasks

model = sys.argv[1] if len(sys.argv)>1 else 'qwen3.5:2b'
if model not in ('qwen3.5:2b','qwen3.5:4b','qwen3.5:9b','qwen3.5:27b'):
    raise ValueError(model)
for task in tasks():
    if task['case'] not in (2,7,14,16,21,22,29,32,36,43,47):
        continue
    text = task['messages'][1]['content']
    before, _, source = text.partition('Passage: ')
    lang = task['target']
    orig = 'German' if lang == 'American English' else 'American English'
    tone = 'formal (Sie in German)' if task['case']==36 else 'automatic'
    instruction = (f'Translate from {orig} to {lang}. Return ONLY the translation of the user message, '
                   f'without commentary. Preserve meaning, pronouns, voice and profanity. Register: {tone}. Style: faithful.')
    passage = source
    if before:
        ctx = before.strip().removeprefix('Before: ').replace('\nAfter: ', ' […] ')
        instruction = (f'Background (never translate this): {ctx}\n{instruction}'
                       ' Translate only what is inside <source>. Be careful who performs each action.')
        passage = '<source>'+source+'</source>'
    payload = dict(model=model, think=False, stream=False, keep_alive='2m',
                   options=dict(num_ctx=4096,num_predict=1400,temperature=0.15),
                   messages=[dict(role='system',content=instruction),dict(role='user',content=passage)])
    conn = http.client.HTTPConnection('127.0.0.1',11434,timeout=600)
    conn.request('POST','/api/chat',json.dumps(payload),{'Content-Type':'application/json'})
    r = json.load(conn.getresponse())
    conn.close()
    print(json.dumps(dict(case=task['case'], source=source, reference=task['reference'],
                          model=model, answer=r['message']['content'], seconds=round(r['total_duration']/1e9,2)),
                     ensure_ascii=False),flush=True)
