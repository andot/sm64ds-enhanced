# Upstream port patches for 0.9.2

These are all the changes the 3DS build needs on top of the pure upstream
`origin/release/game-0.9.2`
(`66c188cfea5a2404634f8e4f584478294fd11a5f`, "Bump the shipped game exe
version resources to 0.9.2"). They are plain git diffs (not `git am`
mailboxes), grouped by area, 40 source files in total:

    01-render-2d.patch    message compositor / 2D text layers (largest)
    02-render-gx.patch    GX renderer, card records, display lists
    03-audio-ds.patch     DS-only audio quality (3DS mix thread can't afford
                          the 0.9.2 HQ default) + the sd_waves_trim stub
    04-boot-hal.patch     boot / HAL plumbing
    05-heap-vtable.patch  heap and vtable fixes
    06-fs-card-io.patch   filesystem and card I/O
    07-misc.patch         types.h and small leftovers

Recreate the worktree on a fresh machine:

    git clone https://github.com/tangosdev/sm64ds-decomp.git sm64ds-decomp
    git -C sm64ds-decomp worktree add -b 3ds/port-0.9.2 ../port-0.9.2 origin/release/game-0.9.2
    git -C port-0.9.2 apply ../port3ds/upstream-patches/0.9.2/*.patch

Generated builds still need the repo-side steps in docs/BUILDING.md:
refresh `port3ds/builder/builder-files/` with the new tree's
`build/assets/romdata.manifest` and `romdata.recipe.tsv`, plus the new ELF.