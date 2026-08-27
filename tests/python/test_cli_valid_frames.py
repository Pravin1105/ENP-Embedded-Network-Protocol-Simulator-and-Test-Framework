import json
import subprocess

def test_cli_valid_ipv4_frames(ens_sim_bin, repo_root):
    fixture_path = repo_root / "tests" / "fixtures" / "valid_ipv4.jsonl"
    res = subprocess.run([ens_sim_bin, "--file", str(fixture_path)], capture_output=True, text=True, check=True)

    lines = res.stdout.strip().split("\n")
    assert len(lines) == 2

    rec1 = json.loads(lines[0])
    assert rec1["id"] == 1
    assert rec1["result"] == "ACCEPTED"
    assert rec1["drop_reason"] == "NONE"
    assert rec1["destination"] == "LOCAL_UNICAST"
    assert rec1["ethertype"] == "IPV4"

    rec2 = json.loads(lines[1])
    assert rec2["id"] == 2
    assert rec2["result"] == "ACCEPTED"
    assert rec2["ethertype"] == "IPV4"

def test_cli_valid_arp_frames(ens_sim_bin, repo_root):
    fixture_path = repo_root / "tests" / "fixtures" / "valid_arp.jsonl"
    res = subprocess.run([ens_sim_bin, "--file", str(fixture_path)], capture_output=True, text=True, check=True)

    lines = res.stdout.strip().split("\n")
    assert len(lines) == 1

    rec = json.loads(lines[0])
    assert rec["result"] == "ACCEPTED"
    assert rec["destination"] == "BROADCAST"
    assert rec["ethertype"] == "ARP"
