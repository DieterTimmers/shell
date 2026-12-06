
import subprocess

from tests.conftest import TEST_COMMANDS_PATH


def test_command_not_found(repo_path):
    with open(repo_path / f"{TEST_COMMANDS_PATH}/error_handling/command_not_found.txt") as test_file:
        program = repo_path / "build/shell"
        output = subprocess.run(program, capture_output=True, stdin=test_file, check=False)
        
    
    assert output.returncode == 0
    assert output.stdout.decode() == "> > "
    assert output.stderr.decode() == "command not found\n"