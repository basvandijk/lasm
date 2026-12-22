## Building

- **First builds compile the program's C files at the same time.** `lasm build` compiled one module after another. Now it compiles up to `LASM_BUILD_JOBS` of them at once (default: the CPUs, at most 8, and fewer when little memory is free). The first build of Conduit's Node server (92 modules) went from 30 to 17 s with 4 jobs, and from 32 to 22 s with 2, on x64 Linux; the peak memory did not change. The output is the same for any number of jobs. With `--verbose`, the C compiler's messages about a file now come together, when that file is done.
