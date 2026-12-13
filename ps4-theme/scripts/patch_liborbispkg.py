"""Patches LibOrbisPkg (commit 643477263b) so PkgTool can build real System Software theme PKGs.
1. Validator accepts the pkg_ps4_theme volume type (the builder already supports it).
2. PKG header iro_tag = SS_THEME (2) for pkg_ps4_theme; upstream always writes 0 ("not a theme").
3. Themes get the same zero entitlement key that AC packages get.
Usage: python patch_liborbispkg.py <path-to-LibOrbisPkg-checkout>"""
import sys, os
root=sys.argv[1]
def patch(rel, old, new):
    p=os.path.join(root,rel); s=open(p,encoding='utf-8-sig').read()
    if old not in s: sys.exit(f'PATCH FAILED: {rel}: pattern not found')
    open(p,'w',encoding='utf-8').write(s.replace(old,new,1)); print('patched',rel)
patch('LibOrbisPkg/GP4/Gp4Validator.cs',
      'case VolumeType.pkg_ps4_ac_data:\n          break;',
      'case VolumeType.pkg_ps4_ac_data:\n          break;\n        case VolumeType.pkg_ps4_theme:\n          break;')
patch('LibOrbisPkg/PKG/PkgBuilder.cs',
      'iro_tag = IROTag.None,',
      'iro_tag = volType == GP4.VolumeType.pkg_ps4_theme ? IROTag.SS_THEME : IROTag.None,')
patch('LibOrbisPkg/GP4/Gp4Project.cs',
      '|| proj.volume.Type == VolumeType.pkg_ps4_ac_nodata))',
      '|| proj.volume.Type == VolumeType.pkg_ps4_ac_nodata\n        || proj.volume.Type == VolumeType.pkg_ps4_theme))')
# 4. Retarget the .NET Core projects from the retired netcoreapp3.0 to net8.0 so they build on current SDKs.
for proj in ('LibOrbisPkg.Core/LibOrbisPkg.Core.csproj', 'PkgTool.Core/PkgTool.Core.csproj'):
    patch(proj, '<TargetFramework>netcoreapp3.0</TargetFramework>', '<TargetFramework>net8.0</TargetFramework>')
