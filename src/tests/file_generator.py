import time
import random

lorem_ipsum = """
Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Natoque penatibus et magnis dis parturient. Sit amet consectetur adipiscing elit pellentesque. Nisl purus in mollis nunc sed id semper risus. A cras semper auctor neque vitae tempus quam pellentesque. Feugiat sed lectus vestibulum mattis ullamcorper velit sed ullamcorper. Id cursus metus aliquam eleifend mi. Nec tincidunt praesent semper feugiat nibh sed pulvinar proin gravida. Lectus proin nibh nisl condimentum id venenatis a condimentum. Tellus at urna condimentum mattis pellentesque id. Nascetur ridiculus mus mauris vitae. Cursus in hac habitasse platea. Porta nibh venenatis cras sed felis eget velit aliquet sagittis. Lectus mauris ultrices eros in. Dictum sit amet justo donec enim diam. Pellentesque adipiscing commodo elit at imperdiet dui accumsan. Aenean et tortor at risus. Facilisi cras fermentum odio eu feugiat pretium nibh ipsum. Condimentum id venenatis a condimentum vitae. Pulvinar elementum integer enim neque volutpat ac tincidunt.

Ullamcorper sit amet risus nullam eget felis eget nunc lobortis. Et ultrices neque ornare aenean euismod elementum nisi quis eleifend. Tortor at risus viverra adipiscing at in. Et sollicitudin ac orci phasellus egestas tellus. Feugiat in ante metus dictum at tempor commodo ullamcorper. Parturient montes nascetur ridiculus mus mauris. Convallis a cras semper auctor neque vitae tempus quam. Ac feugiat sed lectus vestibulum mattis ullamcorper. Cras fermentum odio eu feugiat pretium nibh ipsum consequat nisl. Aliquam ultrices sagittis orci a scelerisque purus semper eget. Fringilla est ullamcorper eget nulla facilisi etiam.

At elementum eu facilisis sed. Mi sit amet mauris commodo quis imperdiet. Eu non diam phasellus vestibulum lorem sed risus ultricies tristique. Ultrices vitae auctor eu augue ut lectus arcu bibendum. Amet venenatis urna cursus eget nunc. Non quam lacus suspendisse faucibus interdum posuere lorem. Rhoncus dolor purus non enim praesent elementum facilisis leo. Id ornare arcu odio ut sem nulla pharetra. Sed risus ultricies tristique nulla aliquet enim tortor at. Fusce id velit ut tortor pretium viverra suspendisse potenti nullam. Laoreet id donec ultrices tincidunt arcu non. Ullamcorper morbi tincidunt ornare massa eget egestas. Nulla facilisi morbi tempus iaculis urna. A diam maecenas sed enim. Nisi quis eleifend quam adipiscing vitae proin sagittis nisl rhoncus. In fermentum posuere urna nec tincidunt praesent semper. Amet est placerat in egestas erat.
"""

def lf_file_gen(file_name:str, count_line_feed:int = 5):
    with open(file_name, "w") as f:
        f.write("\n"*count_line_feed)

def empty_file_gen(file_name:str):
    with open(file_name, "w") as f:
        pass


def random_file_gen(file_name:str, symbol_count:int = 500, char_from:str = 34, char_before:str = 127):
    random.seed(time.time())
    with open(file_name, "w") as f:
        s = ""
        for j in range(symbol_count):
            if 0 < random.randint(1,10) < 2:
                s+= "\n"
                pass
            else:
                s += chr(random.randint(char_from, char_before))
        f.write(s)

def pattern_file_generator(file_name:str):
    with open(file_name, "w") as f:
        s = ""
        for j in range(1,100):
            if j%6 == 0:
                s+='\n'
            elif 0 < random.randint(1,10) < 4:
                pass
            else:
                s += chr(random.randint(97, 122))
        f.write(s)

def lorem_file_gen(file_name:str):
    with open(file_name, "w") as f:
        f.write(lorem_ipsum)


def ascii_file_gen(file_name:str, symbol_count:int = 256):
    with open(file_name, 'w', encoding='utf-8') as file:
        for i in range(symbol_count):
            char = chr(i)
            file.write(f"{i}({hex(i)}) ({char})\n")