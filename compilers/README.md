# Compilers

## sc
This compiler compiles a slow salvo into a single-channel recipe.

Command-line arguments:
 - `-t TOOLKIT_FILE`: gives the toolkit to use, e.g. `data/simeks.txt` for the standard sc90 toolkit. This is expected to be in slmake format, as in `data/simeks.txt`.
 - `-i INFILE`: the slow salvo as a lane-phase list. slmake and pslmake format are both accepted.
 - `[-o OUTFILE]`: file to save the output to, if not given then it is printed out. This is given as a list of glider spearations, starting with 0 for the first glider and also including the safe tie for the next glider at the end.
 - `[-s START_POS]`: starting position for the arm, because the lane-phase list is usually not in the coordinate system you want. Pass a number to adjust all the lane numbers, and append apostrophe (') if you want to make the gliders on the other side.

Currently this only supports one elbow type; the algorithm should work for many elbow types but I always have a bug.

## oncoming
This is designed as a compiler for the [p120 construction arm](https://conwaylife.com/forums/viewtopic.php?f=2&t=1701&p=228066#p228066).

Unfortunately currently you have to manually edit the code to input the recipe and also mess with some parameters otherwise it might not make the recipe in the right place.
