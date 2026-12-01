"""Embed the user-selected Sunny Cordeirinho recording, converted to 24 kHz s8 mono."""
from pathlib import Path
import hashlib
raw=Path('assets/sunny_cordeirinho.pcm').read_bytes()
assert len(raw)>24000
values=[str(x if x<128 else x-256) for x in raw]
Path('source/sunny_cordeirinho.h').write_text('#pragma once\nstatic const int8_t sunny_cordeirinho_pcm[]={'+','.join(values)+'};\nstatic constexpr int sunny_cordeirinho_count='+str(len(raw))+';\n')
print('Sunny Cordeirinho:',len(raw)/24000,'seconds; PCM SHA256',hashlib.sha256(raw).hexdigest())
