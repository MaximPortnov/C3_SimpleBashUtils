import os
import itertools

valgrind = "valgrind --trace-children=yes --track-fds=yes --tool=memcheck --leak-check=yes --track-origins=yes "

def print_progress_bar(start_str:str, num:int, num1:int):
    procent = (num / num1) * 100
    bar_length = 10
    filled_length = int(bar_length * procent / 100)
    print(f"\r{start_str} {num}\t", end="")
    print(f"[{'█' * filled_length}{'.' * (bar_length-filled_length)}]",end=" ")
    print(f"{procent:.2f}%", end=" "*50)


def get_all_combinations(opt:str) -> list[tuple[str]]:
    o = list(map(lambda s: f"-{s}", list(opt)))
    res = []
    for i in range(1,len(o)+1):
        combinations = itertools.combinations(o, i)
        res.extend(combinations)
    return res

def create_dir(solution:str, dir_name:str) -> None:
    os.system(f"mkdir {dir_name}; cd ../{solution}; make rebuild; cp ./s21_{solution} ../tests/{dir_name}/s21_{solution}")
    os.chdir(dir_name)

def delete_dir(dir_name:str):
    os.chdir("..")
    os.system(f"rm {dir_name} -r")