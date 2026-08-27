import json
import subprocess

def test_cli_malformed_short_frames(ens_sim_bin, repo_root):
    fixture_path = repo_root / "tests" / "fixtures" / "malformed.jsonl"
    res = subprocess.run([ens_sim_bin, "--file", str(fixture_path)], capture_output=True, text=True, check=True)

    lines = res.stdout.strip().split("\n")
    assert len(lines) == 2

    rec1 = json.loads(lines[0])
    assert rec1["id"] == 1
    assert rec1["result"] == "DROPPED"
    assert rec1["drop_reason"] == "FRAME_TOO_SHORT"

    rec2 = json.loads(lines[1])
    assert rec2["id"] == 2
    assert rec2["result"] == "DROPPED"
    assert rec2["drop_reason"] == "FRAME_TOO_SHORT"
