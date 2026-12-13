"""Writes theme.gp4.
Volume type note: LibOrbisPkg's builder writes pkg_ps4_theme exactly like pkg_ps4_ac_data
(content type AC, same flags) but its validator refuses the theme label, so we use ac_data.
param.sfo CATEGORY=ac + IRO_TAG=2 is what marks the package as a system theme.
Writes theme.gp4 listing every file in Image0 (run from ps4-theme/)."""
import os, sys
CID=sys.argv[1]; root='Image0'
files=[];dirs=set()
for d,_,fs in os.walk(root):
    for f in sorted(fs):
        p=os.path.relpath(os.path.join(d,f),root).replace('\\','/'); files.append(p)
        parts=p.split('/')[:-1]
        for i in range(1,len(parts)+1): dirs.add('/'.join(parts[:i]))
def tree(prefix,ind):
    kids=sorted(x for x in dirs if x.rsplit('/',1)[0]==prefix and x!=prefix) if prefix else sorted(x for x in dirs if '/' not in x)
    out=''
    for k in kids:
        name=k.split('/')[-1]; inner=tree(k,ind+'  ')
        out+=f'{ind}<dir targ_name="{name}">\n{inner}{ind}</dir>\n' if inner else f'{ind}<dir targ_name="{name}"/>\n'
    return out
x=f'''<?xml version="1.0" encoding="utf-8" standalone="yes"?>
<psproject fmt="gp4" version="1000">
  <volume>
    <volume_type>pkg_ps4_ac_data</volume_type>
    <volume_id>PS4VOLUME</volume_id>
    <volume_ts>2026-12-13 00:00:00</volume_ts>
    <package content_id="{CID}" passcode="00000000000000000000000000000000" entitlement_key="00000000000000000000000000000000"/>
  </volume>
  <files img_no="0">
''' + ''.join(f'    <file targ_path="{p}" orig_path="Image0/{p}"/>\n' for p in sorted(files)) + '''  </files>
  <rootdir>
''' + tree('', '    ') + '''  </rootdir>
</psproject>
'''
open('theme.gp4','w').write(x); print(f'{len(files)} files in theme.gp4')
