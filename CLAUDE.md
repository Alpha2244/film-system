# Film system

The user gives an idea (any story) and usually a style number. You do everything else.
Take each story only from the user's latest request. Never reuse an example story.

## Where things run
- This PC: edit code, run python (styles.py), git and gh. Never compile or render here.
- GitHub Actions: all compiling and rendering.

## For each new idea
1. If the style number is missing, ask for it. Ask nothing else unless the story is unclear.
2. If D:\styles-repo is missing: git clone --depth 1 https://github.com/petergpt/cpp-3d-styles D:\styles-repo
3. Make a new folder: python D:\styles-repo\styles.py extract <style> films/<short-name>
   Never change an older film's folder for a new idea.
4. Read only that folder. Keep run.sh and the renderer. Write a new scene file for the story
   and call it from studio.cpp (or the style's entry point). No CMake.
5. Default length is 6 seconds (144 frames at 24 fps). For longer films, read film/tools/render.py
   in the new folder (--solo, --output, --frames) and tell the user before starting.
6. Commit, push, then render 3 test frames:
   gh workflow run render.yml -f folder=films/<short-name> -f preview=0,72,143
7. Watch the run. If it fails, read gh run view <id> --log-failed and fix it (at most 3 tries).
8. Download the frames into output/<short-name>/ and look at them yourself. Fix cut-off,
   overlapping or unreadable subjects. Then show the user and wait for OK.
9. After OK, run the workflow with no preview, download the MP4 and give its path.

## Changes
If the user asks for a change to the last film, edit that folder and repeat from step 6.

## Safety
Never commit API keys or tokens.

The style is always 04. Never ask for it. Ideas may be first-person.

The style is always 04. Never ask for it. Ideas may be first-person.
