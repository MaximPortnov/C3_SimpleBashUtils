import os
from random import shuffle
import subprocess
import file_generator as fg
from common import get_all_combinations, create_dir, delete_dir

solution:str = "cat"
test_dir:str = f"{solution}_testing"
count_symbol_in_file:int = 300
space:list[int] = [0x0c, 0x0a, 0x0d, 0x09, 0x0b]
random_file_count:int = 4
options:list[str] = ["-A", "-b", "-e", "-E", "-n", "-s", "-t", "-T", "-v"]
options:str = "AbeEnstTv"
cat_res_file_name = f"{solution}_res"
s21_cat_res_file_name = f"s21_{solution}_res"


def files_generator() -> list[str]:
    files:list[str] = []
    for i in range(1,random_file_count+1):
        files.append(f"file{i}.txt")
        fg.random_file_gen(files[-1])
    files.append("empty.txt")
    fg.empty_file_gen(files[-1])
    files.append("line_feed.txt")
    fg.lf_file_gen(files[-1])
    files.append("ascii.txt")
    fg.ascii_file_gen(files[-1])
    files.append("lorem.txt")
    fg.lorem_file_gen(files[-1])
    shuffle(files)
    return files


def main():
    create_dir(solution, test_dir)
    files = files_generator()
    all_combinations = get_all_combinations(options)
    fail: int = 0
    for i, j in enumerate(all_combinations):
        print(f"test number: {i}", end="\t")
        command1 = f"{solution} {' '.join(j)} {' '.join(files)} > {cat_res_file_name}"
        command2 = f"./s21_{solution} {' '.join(j)} {' '.join(files)} > {s21_cat_res_file_name}"

        os.system(f"{command1} ; {command2}")
        output = subprocess.run(f"diff {cat_res_file_name} {s21_cat_res_file_name} -s", shell=True, encoding="utf-8", check=False, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        if output.returncode != 0:
            print("FAIL")
            fail = 1
            print(f"{'-'*50}\n{command1}\n{command2}\n\n{output.stdout}\n{'-'*50}")
            break
        else:
            print("SUCCESSFUL")
    if not fail:
        delete_dir(test_dir)


if __name__ == '__main__':
    main()