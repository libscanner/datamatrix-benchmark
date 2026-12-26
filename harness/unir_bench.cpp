// unir (our library, Universal Reader) in-process harness.
//
//   unir_bench <frames.lst> <out.tsv> [warmup_frames=20] [reps=3] [mode=dm]
//
// mode:
//   dm (default, used for the published numbers) — what a user sets for a line
//       with DataMatrix: symbologies = DataMatrix, one code per frame,
//       Settings::Mode::Single (every frame decoded on its own, no hint carried
//       over from the previous frame).
//   all — the same for an unknown code type: all symbologies, one code.
// In both modes the scout network is on (Settings::NetMode::On, CLI --net on):
// every published unir number is taken with it; threads = 1 (the scan runs on the calling thread) and the
// default 10 s safety limit (Settings::timeoutMs) is kept.
//
// Timed: only Scanner::scan() on an in-memory 8-bit gray buffer.
// Output: idx \t rep \t ok \t hex(text) \t ms \t timedOut
#include <unir/Unir.h>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
#include "pgm.h"

int main(int argc, char** argv) {
    if (argc < 3) { std::fprintf(stderr, "usage: unir_bench list out.tsv [warmup] [reps] [dm|all]\n"); return 2; }
    const int warm = argc > 3 ? std::atoi(argv[3]) : 20;
    const int reps = argc > 4 ? std::atoi(argv[4]) : 3;
    char** paths = nullptr;
    const int n = read_list(argv[1], &paths);
    std::vector<PgmImage> imgs(n);
    for (int i = 0; i < n; ++i)
        if (!pgm_load(paths[i], &imgs[i])) { std::fprintf(stderr, "cannot load %s\n", paths[i]); return 1; }

    const std::string mode = argc > 5 ? argv[5] : "dm";
    unir::Settings s;
    s.maxCodes = 1;
    s.threads = 1;
    s.mode = unir::Settings::Mode::Single;
    s.netMode = unir::Settings::NetMode::On;
    if (mode == "dm") s.symbologies = static_cast<unir::Symbologies>(unir::Symbology::DataMatrix);
    else if (mode != "all") { std::fprintf(stderr, "unknown mode %s\n", mode.c_str()); return 2; }
    const unir::Scanner scanner(s);
    auto view = [&](int i) {
        return unir::ImageView{ imgs[i].data, imgs[i].w, imgs[i].h, imgs[i].w, unir::PixelFormat::Gray8 };
    };
    for (int i = 0; i < warm && i < n; ++i) (void)scanner.scan(view(i));

    FILE* out = std::fopen(argv[2], "wb");
    for (int r = 1; r <= reps; ++r) {
        for (int i = 0; i < n; ++i) {
            const auto t0 = std::chrono::steady_clock::now();
            const unir::ScanResult res = scanner.scan(view(i));
            const auto t1 = std::chrono::steady_clock::now();
            const double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
            const std::string& t = res.text();
            std::fprintf(out, "%d\t%d\t%d\t", i, r, res.ok() ? 1 : 0);
            put_hex(out, reinterpret_cast<const unsigned char*>(t.data()), res.ok() ? t.size() : 0);
            std::fprintf(out, "\t%.4f\t%d\n", ms, res.timedOut ? 1 : 0);
        }
        std::fflush(out);
        std::fprintf(stderr, "unir rep %d done\n", r);
    }
    std::fclose(out);
    return 0;
}
