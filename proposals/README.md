# Proposals

Workers do not edit shared files (`symbols.txt`, `tools/`, `Makefile`, `include/`, `config/`).
Each TU branch appends what it needs changed to `proposals/tu/<module>-<tu>.md`: header fixes
(prototype or struct field, with the asm/match evidence), symbol names, TU splits or merges (with
the experiment, e.g. "f only matches as the first function of a file"). The lead merges them.
