import subprocess


def test_echo_hoi(repo_path):
    with open(repo_path / "tests/e2e/commands/happy_flow/echo_hoi.txt") as test_file:
        program = repo_path / "build/shell"
        output = subprocess.run(program, capture_output=True, stdin=test_file, check=False)
        
    
    assert output.returncode == 0
    assert output.stdout.decode() == "> hoi\n> "

    