# valgrind --trace-children=yes --track-fds=yes --tool=memcheck --leak-check=yes --track-origins=yes
from grep_test import * 
import time
from common import print_progress_bar, valgrind


test_dir = f"{solution}_valgrind"
res_file = f"{solution}_valgrind_test.log"
options:str = "ivclnhsofe"
options_error:str = "iv3ltfe"


def main():
    create_dir(solution, test_dir)
    files = files_generator()
    fail: int = 0
    all_combinations = get_all_combinations(options)
    fg.pattern_file_generator(pattern_file)
    file = open(res_file, 'w')
    l = len(all_combinations)
    # l = 3
    start_time = time.time()
    for i, j in enumerate(all_combinations[:l]):
        print_progress_bar("test number", i+1, l)
        command2 = valgrind + f"./s21_{solution} -f {pattern_file} {' '.join(j)} {' '.join(files)} "
        subprocess.run(command2, shell=True, stdout=subprocess.PIPE, stderr=file)
    file.close()
    end_time = time.time()
    print(f"\n{(end_time-start_time):.3f}s")
    output = subprocess.run(f"grep -E '.*ERROR SUMMARY: [0].*' {res_file} -c", shell=True, stdout=subprocess.PIPE)
    subprocess.run(f"grep -E '.*ERROR SUMMARY: [^0].*' {res_file} -n", shell=True)
    os.system(f"mv ./{res_file} ..")
    suc = int(output.stdout)
    print(f"SUCCESSFUL: {suc}")
    print(f"FAIL: {l - suc}")
    if suc == l:
        delete_dir(test_dir)

if __name__ == '__main__':
   main()