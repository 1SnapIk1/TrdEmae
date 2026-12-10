#!/bin/bash

rm -f *.pdf *.aux *.log *.toc
python3 build_contents.py > contents.tex
lualatex -shell-escape -jobname=icpc-trd main.tex
lualatex -shell-escape -jobname=icpc-trd main.tex
lualatex -shell-escape -jobname=icpc-trd main.tex
find . -type f -regextype posix-extended -regex '^.+\.(aux|toc|bcf|blg|bbl|log|xml|out)$' -delete
rm -f contents.tex
