# Other useful tools

## [pslmake](https://gitlab.com/apgoucher/pslmake) by Adam P. Goucher

Program for finding slow-salvo constructions, an improved version of slmake which produces much better constructions.

## [GoL_destroy](https://github.com/simeksgol/GoL_destroy) by Simon Ekström

Given an arbitrary pattern, adds "seeds of destruction" that cause it to die out. It's kind of limited:

- it only supports a few seeds (that don't include e.g. pond which is very cheap)
- it's greedy, and has a tendency to get stuck on moderately large patterns

But it's still useful with some care.

## [gSoD](https://github.com/Hippo-69/CGoL_gSoD) by Hippo.69

A GoL_destroy like program but with soem improvements. This searches for a destruction triggered by a glider from a given direction, with added "seeds of destruction" to complete cleanup. It also is explicitly designed to avoid the above mentioned issues with GoL_destroy. I wrote some documentation [here](searchers/gsod_docs.md).
