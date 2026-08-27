import os
import subprocess
import pytest
from pathlib import Path

@pytest.fixture
def repo_root():
    return Path(__file__).parent.parent.parent

@pytest.fixture
def ens_sim_bin(repo_root):
    bin_path = repo_root / "build" / "ens_sim"
    if not bin_path.exists():
        subprocess.run(["make", "all"], cwd=repo_root, check=True)
    return str(bin_path)
