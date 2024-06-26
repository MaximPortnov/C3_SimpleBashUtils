import os, sys
from random import randint, choice, seed, shuffle,random
import itertools
import subprocess

import file_generator as fg
from common import get_all_combinations, create_dir, delete_dir, print_progress_bar

solution:str = "grep"
test_dir:str = f"{solution}_testing"
count_symbol_in_file:int = 500
random_file_count:int = 4
patterns_count = 100
options:str = "ivclnhsofe"
grep_res_file_name = f"{solution}_res"
s21_grep_res_file_name = f"s21_{solution}_res"
pattern_file = "patterns.txt"
random_combinations = False
random_combinations_chance = 0.5

def files_generator() -> list[str]:
    files:list[str] = []
    files.append("empty.txt")
    fg.empty_file_gen(files[-1])
    for i in range(1,random_file_count+1):
        files.append(f"file{i}.txt")
        fg.random_file_gen(files[-1], count_symbol_in_file, 97, 122)
    files.append("lfd.txt")
    fg.lf_file_gen(files[-1])
    return files


def main():
    create_dir(solution, test_dir)
    files = files_generator()
    fail: int = 0
    all_combinations = get_all_combinations(options)
    l = len(all_combinations)
    counter = 0
    fg.pattern_file_generator(pattern_file)
    for i, j in enumerate(all_combinations):
        if random_combinations and (random() < random_combinations_chance):
            continue
        print(f"test number: {counter}", end="\t")
        command1 = f"{solution} -e IpSume -f {pattern_file} {' '.join(j)} {' '.join(files)} > {grep_res_file_name}"
        command2 = f"./s21_{solution} -e IpSume -f {pattern_file} {' '.join(j)} {' '.join(files)} > {s21_grep_res_file_name}"
        if "-c" in sys.argv[1:]:
            print(f"\n{command1}\n{command2}")
        os.system(f"{command1} ; {command2}")
        output = subprocess.run(f"diff {grep_res_file_name} {s21_grep_res_file_name} -s", shell=True,encoding="utf-8", check=False, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        if output.returncode != 0:
            print("FAIL")
            print()
            fail = 1
            print(f"{'-'*50}\n{command1}\n{command2}\n\n{output.stdout}\n{'-'*50}")
            break
        else:
            print("SUCCESSFUL")
            if "-c" in sys.argv[1:]:
                print()
        counter+=1

    print()
    if not fail:
        delete_dir(test_dir)

def main1():
    create_dir(solution, test_dir)
    files = files_generator()
    fail: int = 0
    all_combinations = get_all_combinations(options)
    l = len(all_combinations)
    counter = 0
    fg.pattern_file_generator(pattern_file)
    for i, j in enumerate(all_combinations):
        if random_combinations and (random() < random_combinations_chance):
            continue
        print(f"test number: {counter}", end="\t")
        p = ''.join(map(chr, [randint(97,122) for _ in range(3)]))
        command1 = f"{solution} {p} {' '.join(j)} {' '.join(files)} > {grep_res_file_name}"
        command2 = f"./s21_{solution} {p} {' '.join(j)} {' '.join(files)} > {s21_grep_res_file_name}"
        if "-c" in sys.argv[1:]:
            print(f"\n{command1}\n{command2}")
        os.system(f"{command1} ; {command2}")
        output = subprocess.run(f"diff {grep_res_file_name} {s21_grep_res_file_name} -s", shell=True,encoding="utf-8", check=False, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        if output.returncode != 0:
            print("FAIL")
            print()
            fail = 1
            print(f"{'-'*50}\n{command1}\n{command2}\n\n{output.stdout}\n{'-'*50}")
            break
        else:
            print("SUCCESSFUL")
            if "-c" in sys.argv[1:]:
                print()
        counter+=1

    print()
    if not fail:
        delete_dir(test_dir)

if __name__ == '__main__':
    if "-t" in sys.argv[1:]:
        main1()
    else:
        main()