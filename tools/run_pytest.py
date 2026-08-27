#!/usr/bin/env python3
import json
import os
import subprocess
import sys
import unittest
from pathlib import Path

REPO_ROOT = Path(__file__).parent.parent
ENS_SIM_BIN = REPO_ROOT / "build" / "ens_sim"

class TestENPIntegration(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        if not ENS_SIM_BIN.exists():
            subprocess.run(["make", "clean"], cwd=REPO_ROOT, check=True)
            subprocess.run(["make", "all"], cwd=REPO_ROOT, check=True)

    def test_valid_ipv4_frames(self):
        fixture_path = REPO_ROOT / "tests" / "fixtures" / "valid_ipv4.jsonl"
        res = subprocess.run([str(ENS_SIM_BIN), "--file", str(fixture_path)], capture_output=True, text=True, check=True)
        lines = [l for l in res.stdout.strip().split("\n") if l]
        self.assertEqual(len(lines), 2)

        rec1 = json.loads(lines[0])
        self.assertEqual(rec1["id"], 1)
        self.assertEqual(rec1["result"], "ACCEPTED")
        self.assertEqual(rec1["drop_reason"], "NONE")
        self.assertEqual(rec1["destination"], "LOCAL_UNICAST")
        self.assertEqual(rec1["ethertype"], "IPV4")

        rec2 = json.loads(lines[1])
        self.assertEqual(rec2["id"], 2)
        self.assertEqual(rec2["result"], "ACCEPTED")
        self.assertEqual(rec2["ethertype"], "IPV4")

    def test_valid_arp_frames(self):
        fixture_path = REPO_ROOT / "tests" / "fixtures" / "valid_arp.jsonl"
        res = subprocess.run([str(ENS_SIM_BIN), "--file", str(fixture_path)], capture_output=True, text=True, check=True)
        lines = [l for l in res.stdout.strip().split("\n") if l]
        self.assertEqual(len(lines), 1)

        rec = json.loads(lines[0])
        self.assertEqual(rec["result"], "ACCEPTED")
        self.assertEqual(rec["destination"], "BROADCAST")
        self.assertEqual(rec["ethertype"], "ARP")

    def test_malformed_short_frames(self):
        fixture_path = REPO_ROOT / "tests" / "fixtures" / "malformed.jsonl"
        res = subprocess.run([str(ENS_SIM_BIN), "--file", str(fixture_path)], capture_output=True, text=True, check=True)
        lines = [l for l in res.stdout.strip().split("\n") if l]
        self.assertEqual(len(lines), 2)

        rec1 = json.loads(lines[0])
        self.assertEqual(rec1["id"], 1)
        self.assertEqual(rec1["result"], "DROPPED")
        self.assertEqual(rec1["drop_reason"], "FRAME_TOO_SHORT")

    def test_regression_summary(self):
        fixture_path = REPO_ROOT / "tests" / "fixtures" / "valid_ipv4.jsonl"
        res = subprocess.run([str(ENS_SIM_BIN), "--file", str(fixture_path), "--summary"], capture_output=True, text=True, check=True)
        self.assertIn("RUN SUMMARY", res.stdout)
        self.assertIn("frames injected        2", res.stdout)
        self.assertIn("frames accepted        2", res.stdout)
        self.assertIn("frames dropped         0", res.stdout)
        self.assertIn("injected == accepted + dropped   PASS", res.stdout)

if __name__ == "__main__":
    unittest.main()
