#!/usr/bin/env python3
"""Non-optimistic evidence summary; a trampoline jump is NOT a working vxGOS."""
from pathlib import Path
import json
import re
import sys

def ppm(path):
    raw=Path(path).read_bytes()
    m=re.match(rb"P6\s+(\d+)\s+(\d+)\s+255\s",raw)
    if not m or (int(m[1]),int(m[2]))!=(320,528): return None
    return raw[m.end():]

def main(directory):
    p=Path(directory)
    serial=(p/"serial.log").read_text(errors="replace") if (p/"serial.log").exists() else ""
    first=ppm(p/"startup.ppm") if (p/"startup.ppm").exists() else None
    final=ppm(p/"final.ppm") if (p/"final.ppm").exists() else None
    summary={
        "hh3_abi_ready":"PE: ABI_READY" in serial,
        "wrapper_entered":"VXGOS: WRAPPER_READY" in serial,
        "unmodified_vxgos_bootloader_entered":"VXGOS: JUMP_IMAGE" in serial,
        "firmware_exception":"PE: FAULT" in serial,
        "vxgos_raw_image_returned":"VXGOS: IMAGE_RETURN" in serial,
        "app_return":"PE: APP_RETURN" in serial,
        "framebuffer_changed":first is not None and final is not None and first!=final,
        "framebuffer_nonuniform":final is not None and any(final[i:i+3]!=final[:3] for i in range(3,len(final),3)),
        "evidence_limit":"Image entry and changed pixels do not prove kernel boot. Source vxGOS uses Casio ROM allocator; synthetic firmware may not supply it."
    }
    (p.parent/"vxgos-analysis.json").write_text(json.dumps(summary,indent=2)+"\n")
    print(json.dumps(summary,indent=2))
    return 0 if summary["unmodified_vxgos_bootloader_entered"] and not summary["firmware_exception"] else 1

if __name__=="__main__":
    raise SystemExit(main(sys.argv[1]))
