"""Writes theme.gp4.
Uses volume type pkg_ps4_theme. Needs PkgTool built from LibOrbisPkg with
scripts/patch_liborbispkg.py applied (upstream refuses the theme type and never
writes the PKG header iro_tag, so the PS4 installs the package as a plain add-on).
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
    <volume_type>pkg_ps4_theme</volume_type>
    <volume_id>PS4VOLUME</volume_id>
    <volume_ts>2026-12-13 00:00:00</volume_ts>
    <package content_id="{CID}" passcode="00000000000000000000000000000000"/>
  </volume>
  <files img_no="0">
''' + ''.join(f'    <file targ_path="{p}" orig_path="Image0/{p}"/>\n' for p in sorted(files)) + '''  </files>
  <rootdir>
''' + tree('', '    ') + '''  </rootdir>
</psproject>
'''
open('theme.gp4','w').write(x); print(f'{len(files)} files in theme.gp4')
