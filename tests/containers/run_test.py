#!/usr/bin/python

import re
import subprocess
import sys
from pathlib import Path

CXX = "clang++ -Wall -Wextra -Wpedantic -O0"

MAIN_F = """
int main()
{
    bool (*tests[])() = {
        TEST_FUNS
    };

    int i = 1;
    for(bool (*test)() : tests){
        if(!test){ i++; continue; }
        std::cout << "Test " << i++ << ": ";
        bool ret = test();
        std::cout << " - " <<
        (ret ? "\033[92mPassed\033[0m":"\033[91mFailed\033[0m" )
        << std::endl;
    }
}
"""

def main():
    arg = sys.argv[-1]

    if(not arg.endswith(".cpp")):
        print(f"{arg} is not a .cpp file. Exiting")
        sys.exit(-1)

    if(not Path(arg).exists()):
        print(f"{arg} does not exist")
        sys.exit(-1)

    with open(arg) as fd:
        test_code = fd.read()

    pattern = re.compile(r"bool (test_[0-9]+)")
    test_funs = re.findall(pattern, test_code)

    ignore_pattern = re.compile(r"IGNORE (test_[0-9]+)")
    ignore_funs = set(re.findall(ignore_pattern, test_code))

    test_funs = [
        fun if fun not in ignore_funs else "nullptr"
        for fun in test_funs
    ]

    main_f = test_code + "\n" + MAIN_F.replace(
        "TEST_FUNS",
        ','.join(test_funs)
    )

    file_name = f".{arg}"

    with open(file_name, 'w') as fd:
        fd.write(main_f)

    compile_cmd = CXX + " " + file_name
    print(compile_cmd)
    print('-'*80)
    subprocess.run(compile_cmd.split(), check = True)

    print("./a.out")
    print('-'*80)
    subprocess.run(["./a.out"], check = True)


if __name__ == "__main__":
    main()
