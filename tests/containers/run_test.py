#!/usr/bin/python

import re
import subprocess
import sys
from pathlib import Path

MAIN_F = """
int main()
{
    bool (*tests[])() = {
        test_funs
    };

    int i = 1;
    for(bool (*test)() : tests){
        std::cout << "Test " << i++ << ": ";
        bool ret = test();
        std::cout << " - " << (ret ? "Passed":"Failed" ) << std::endl;
    }
}
"""

def main():
    arg = sys.argv[-1]

    if(not Path(arg).exists()):
        print(f"{arg} does not exist")
        sys.exit(-1)

    pattern = re.compile(r"bool (test[0-9]+)")
    with open(arg) as fd:
        test_code = fd.read()

    test_funs = re.findall(pattern, test_code)

    main_f = test_code + "\n" + MAIN_F.replace(
        "test_funs",
        ','.join(test_funs)
    )

    file_name = f".{arg}"

    with open(file_name, 'w') as fd:
        fd.write(main_f)

    subprocess.run(["g++", file_name], check = True)
    subprocess.run(["./a.out"], check = True)


if __name__ == "__main__":
    main()
