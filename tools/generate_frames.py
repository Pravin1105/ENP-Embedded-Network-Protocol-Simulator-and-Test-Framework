#!/usr/bin/env python3
import json
import random
import sys
from pathlib import Path

def generate_random_frame(rnd: random.Random, frame_id: int) -> dict:
    types = ["ipv4", "arp", "ipv6", "foreign", "short"]
    choice = rnd.choice(types)

    local_mac = "020000000001"
    bcast_mac = "ffffffffffff"
    foreign_mac = "102030405060"

    if choice == "ipv4":
        dst = local_mac
        ethertype = "0800"
        payload = "".join(rnd.choices("0123456789abcdef", k=64))
    elif choice == "arp":
        dst = bcast_mac
        ethertype = "0806"
        payload = "0001080006040001102030405060c0a80101000000000000c0a80102"
    elif choice == "ipv6":
        dst = "333300000001"
        ethertype = "86dd"
        payload = "".join(rnd.choices("0123456789abcdef", k=80))
    elif choice == "foreign":
        dst = foreign_mac
        ethertype = "0800"
        payload = "deadbeef"
    else:  # short
        dst = "020000"
        ethertype = ""
        payload = ""

    src = "102030405060"
    frame_hex = dst + src + ethertype + payload
    return {"id": frame_id, "frame_hex": frame_hex}

def main():
    seed = 42
    count = 100
    if len(sys.argv) > 1:
        seed = int(sys.argv[1])
    if len(sys.argv) > 2:
        count = int(sys.argv[2])

    rnd = random.Random(seed)
    fixtures_dir = Path(__file__).parent.parent / "tests" / "fixtures"
    fixtures_dir.mkdir(parents=True, exist_ok=True)

    stress_file = fixtures_dir / "stress.jsonl"
    with open(stress_file, "w") as f:
        for i in range(1, count + 1):
            frame = generate_random_frame(rnd, i)
            f.write(json.dumps(frame) + "\n")

    print(f"Generated {count} frames to {stress_file} (seed={seed})")

if __name__ == "__main__":
    main()
