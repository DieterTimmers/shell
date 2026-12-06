import subprocess
from pathlib import Path

import pytest

TEST_COMMANDS_PATH = "tests/e2e/commands"


@pytest.fixture(scope="session")
def repo_path():
    path = Path(__file__).resolve()
    return path.parents[1]

@pytest.fixture(scope="session", autouse=True)
def build_shell(repo_path):
    subprocess.run(f"cmake --build {repo_path}/build", check=True, shell=True)
