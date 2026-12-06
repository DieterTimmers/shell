import subprocess

from tests.conftest import TEST_COMMANDS_PATH


def test_echo_hoi(repo_path):
    with open(repo_path / f"{TEST_COMMANDS_PATH}/happy_flow/echo_hoi.txt") as test_file:
        program = repo_path / "build/shell"
        output = subprocess.run(program, capture_output=True, stdin=test_file, check=False)
        
    
    assert output.returncode == 0
    assert output.stdout.decode() == "> hoi\n> "

def test_and(repo_path):
    with open(repo_path / f"{TEST_COMMANDS_PATH}/happy_flow/and.txt") as test_file:
        program = repo_path / "build/shell"
        output = subprocess.run(program, capture_output=True, stdin=test_file, check=False)
        
    
    assert output.returncode == 0
    assert output.stdout.decode() == "> hoi\n> doei \n"
    