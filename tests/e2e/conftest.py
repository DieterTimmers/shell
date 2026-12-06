import subprocess
from pathlib import Path

import pytest


@pytest.fixture(scope="session")
def repo_path():
    path = Path(__file__).resolve()
    return path.parents[2]

@pytest.fixture(scope="session", autouse=True)
def build_shell(repo_path):
    subprocess.run(f"cmake --build {repo_path}/build", check=True, shell=True)
