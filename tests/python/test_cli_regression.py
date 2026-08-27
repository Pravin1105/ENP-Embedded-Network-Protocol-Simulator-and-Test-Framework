import subprocess

def test_cli_regression_summary_pass(ens_sim_bin, repo_root):
    fixture_path = repo_root / "tests" / "fixtures" / "valid_ipv4.jsonl"
    res = subprocess.run([ens_sim_bin, "--file", str(fixture_path), "--summary"], capture_output=True, text=True, check=True)

    assert "RUN SUMMARY" in res.stdout
    assert "frames injected        2" in res.stdout
    assert "frames accepted        2" in res.stdout
    assert "frames dropped         0" in res.stdout
    assert "injected == accepted + dropped   PASS" in res.stdout
