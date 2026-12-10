import sys
from pathlib import Path
import re

# Filename without extension
def format_name(filename):
    name = " ".join(
        x[0].upper() + x[1:]
        for x in filename.split("-") 
        if len(x) > 0)
    if "$" not in name:
        name = re.sub(r'O\((?:[^()]|\([^()]*\))*\)',
                      lambda m: f'${m.group(0)}$', name)
    def fix_math(m):
        inner = re.sub(r'(?<!\\)log\s*', r'\\log ', m.group(1))
        return '$' + inner.strip() + '$'

    return re.sub(r'\$(.+?)\$', fix_math, name)

def remove_number(name):
    return name[name.index(".")+1:]

def main():
    include_cmds = {
        ".cpp": "\\inputminted{cpp}",
        ".sh": "\\includescript",
        ".tex": "\\input",
        ".texs": "\\includetex",
        ".py": "\\inputminted{py}",
        ".bash": "\\inputminted{bash}"
        # Can be expanded to more langs if needed
    }
    workdir_path = Path('.').absolute()
    source_path = workdir_path / 'src'

    subdirs: list[Path] = sorted([i for i in source_path.iterdir() if i.is_dir()])
    for dirpath in subdirs:
        section_name = format_name(remove_number(dirpath.name))
        print("\\section{{{}}}".format(section_name))

        files: list[Path] = sorted([i for i in dirpath.iterdir() if i.is_file()])
        for filepath in files:
            filename, fileext = filepath.stem, filepath.suffix
            if fileext not in include_cmds.keys():
                sys.stderr.write("Found unsupported source file {}. Skipping.\n".format(filepath))
                continue
            if (filename.count(".")==0):
                continue    
            subsection_name = format_name(remove_number(filename))


            file_relpath = filepath.relative_to(workdir_path)

            print("\\subsection{{{}}}".format(subsection_name))
            if fileext == ".tex":
                print("{}{{\"{}\"}}".format(include_cmds[fileext], file_relpath))
            else:
                print("{}{{{}}}".format(include_cmds[fileext], file_relpath))

if __name__ == "__main__":
    main()