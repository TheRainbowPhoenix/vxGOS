#!/usr/bin/env python3
"""Check vxGOS fxcp400 relocatable raw-image boot header before HH3 wrapping."""
import json
from pathlib import Path
import struct
import sys

def inspect(path):
    data=Path(path).read_bytes()
    if not 32<=len(data)<=0x80000:
        raise ValueError(f"image is {len(data)} bytes; trampoline reserves 0x80000")
    if data[:8]!=bytes.fromhex("d002d103d204d303"):
        raise ValueError(f"unexpected fxcp400 boot instruction header: {data[:8].hex()}")
    total,kernel_size,kernel_off=struct.unpack_from(">III",data,16)
    if total!=len(data):
        raise ValueError(f"header total {total} != file size {len(data)}")
    if kernel_off<32 or kernel_size==0 or kernel_off+kernel_size>len(data):
        raise ValueError("invalid embedded kernel offset or size")
    return {"size":len(data),"kernel_offset":kernel_off,"kernel_size":kernel_size,
            "original_header":data[:32].hex()}

if __name__=="__main__":
    try:
        print(json.dumps(inspect(sys.argv[1]),indent=2))
    except (ValueError,IndexError) as e:
        print("VXGOS image validation failed:",str(e),file=sys.stderr)
        raise SystemExit(1)
