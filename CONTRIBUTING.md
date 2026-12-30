# Helping out

**Found a problem or have an idea?** [Open an issue](../../issues/new/choose). For a problem, add the file `mw3ss.log` from the
game folder, before you start the game again. Everything here is public: leave out names, e-mail addresses and the like.

**Want to fix something?** Pull requests that address an issue are welcome.

1. Pick an open issue, or open one first, and say there that you are working on it, so that two people do not do the same work.
2. Build with `build-msvc.cmd` (Visual Studio 2022 with the C++ desktop workload), or `sh build.sh`
   ([llvm-mingw](https://github.com/mstorsjo/llvm-mingw)).
3. If you change a hook or the sticks, run `build-msvc.cmd check` and then `build\check\check.exe "FOLDER OF THE GAME\iw5sp.exe"`.
   It needs your own copy of the game and does not start it.
4. Try the change in the game, offline. Add a line under *Not released yet* in [CHANGELOG.md](CHANGELOG.md) that says what you
   tried and what you did not.
5. Mention the issue in the pull request, for example "Fixes #12".

Please keep to [docs/PRINCIPLES.md](docs/PRINCIPLES.md), and leave out files of the games, `.exe` and `.dll` files, parts of
projects whose licence does not allow it, and names or folder paths of people. Using AI is fine; say so in the pull request
and test the result yourself.

Not every issue or pull request gets an answer.
