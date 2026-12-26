# DataMatrix readers on synthetic frames

1368 frames, 720×540, one code per frame on a white label on a grey background with uneven light. One condition is varied at a time; the rest stay nominal (4 px per module, random rotation 0–360°, print contrast 0.85, noise σ = 3). 12 frames per point: symbols 16×16, 22×22 and 40×40 in turn, random digits filling 60–85 % of capacity (the "no padding" axis: 100 %). Frames, expected strings and the generator are published with this report.

**Read** = decoded string equals the encoded one. **Wrong** = a non-empty string that differs from the encoded one.

## Overall

| library | read | read % | wrong | median ms (all frames) | median ms (read frames) | CPU mean / min % |
|---|---:|---:|---:|---:|---:|---:|
| unir 1.2.27 --net on | 1166/1368 | 85.2 % | 0 | 11.8 | 11.4 | 218 / 103 |
| zxing-cpp | 955/1368 | 69.8 % | 0 | 1.4 | 1.4 | 156 / 156 |
| ZXing (Java) | 43/1368 | 3.1 % | 0 | 0.5 | 0.7 | 138 / 138 |
| libdmtx | 892/1368 | 65.2 % | 0 | 11.1 | 5.0 | 233 / 111 |

**Sanity check — nominal frames** (96 frames with no added distortion, taken from the nominal point of several axes): unir 1.2.27 --net on 96/96, zxing-cpp 95/96, ZXing (Java) 8/96, libdmtx 96/96. The symbols are standard ECC 200 that other readers decode.

## Limit per condition

Worst value, moving away from the nominal one, at which a library still reads ≥ 90% of the frames of the point (module size: smallest; dot gain: range both ways); "—" = not even at the nominal value.

| condition | unir 1.2.27 --net on | zxing-cpp | ZXing (Java) | libdmtx |
|---|---:|---:|---:|---:|
| module px | 1.2 | 2.0 | — | 2.5 |
| rotation deg | 45 | 20 | — | 30 |
| defocus sigma px | 1.8 | 1.5 | — | 1.2 |
| motion blur px | 6 | 4 | — | 5 |
| noise sigma | 45 | 30 | — | 10 |
| print contrast | 0.08 | 0.12 | — | 0.12 |
| jpeg quality | 5 | 5 | — | 10 |
| tilt deg | 70 | 60 | — | 50 |
| dot gain | -0.55 … +0.7 | -0.3 … +0.3 | — | -0.3 … +0.3 |
| damage share | 0.1 | 0.05 | — | 0.05 |
| damage share, no padding | 0.05 | 0.05 | — | 0.05 |
| cylinder bend deg | 180 | 150 | — | 60 |
| wave modules | 0.5 | 0.25 | — | 0 |
| crumpled paper modules | 0.15 | 0.15 | — | 0 |
| plastic bag modules | 0.25 | 0.25 | — | 0.25 |
| inverted (light on dark) | 1 | 1 | — | 1 |

## Read share per point, %

### module px

| value | unir 1.2.27 --net on | zxing-cpp | ZXing (Java) | libdmtx |
|---:|---:|---:|---:|---:|
| 1.2 | 100 | 0 | 0 | 0 |
| 1.4 | 100 | 0 | 0 | 8 |
| 1.6 | 100 | 17 | 0 | 25 |
| 1.8 | 100 | 50 | 0 | 33 |
| 2.0 | 100 | 100 | 0 | 58 |
| 2.2 | 100 | 92 | 0 | 75 |
| 2.5 | 100 | 100 | 0 | 92 |
| 3.0 | 100 | 100 | 0 | 92 |
| 4.0 | 100 | 100 | 8 | 100 |
| 6.0 | 100 | 100 | 0 | 100 |

### rotation deg

| value | unir 1.2.27 --net on | zxing-cpp | ZXing (Java) | libdmtx |
|---:|---:|---:|---:|---:|
| 0 | 100 | 100 | 0 | 92 |
| 5 | 100 | 100 | 8 | 92 |
| 10 | 100 | 100 | 8 | 100 |
| 15 | 100 | 100 | 0 | 92 |
| 20 | 100 | 92 | 0 | 92 |
| 25 | 100 | 75 | 0 | 100 |
| 30 | 100 | 100 | 0 | 92 |
| 35 | 100 | 83 | 0 | 83 |
| 40 | 100 | 100 | 0 | 75 |
| 45 | 100 | 100 | 0 | 58 |

### defocus sigma px

| value | unir 1.2.27 --net on | zxing-cpp | ZXing (Java) | libdmtx |
|---:|---:|---:|---:|---:|
| 0 | 100 | 100 | 0 | 100 |
| 0.5 | 100 | 100 | 8 | 100 |
| 0.8 | 100 | 100 | 8 | 92 |
| 1.0 | 100 | 100 | 0 | 100 |
| 1.2 | 100 | 92 | 25 | 100 |
| 1.5 | 100 | 100 | 8 | 83 |
| 1.8 | 100 | 75 | 0 | 67 |
| 2.2 | 67 | 0 | 0 | 0 |
| 2.6 | 0 | 0 | 0 | 0 |
| 3.0 | 0 | 0 | 0 | 0 |

### motion blur px

| value | unir 1.2.27 --net on | zxing-cpp | ZXing (Java) | libdmtx |
|---:|---:|---:|---:|---:|
| 0 | 100 | 100 | 8 | 100 |
| 2 | 100 | 100 | 8 | 100 |
| 3 | 100 | 100 | 8 | 100 |
| 4 | 100 | 100 | 0 | 100 |
| 5 | 100 | 83 | 0 | 92 |
| 6 | 100 | 92 | 8 | 33 |
| 8 | 25 | 0 | 0 | 0 |
| 10 | 8 | 0 | 0 | 0 |

### noise sigma

| value | unir 1.2.27 --net on | zxing-cpp | ZXing (Java) | libdmtx |
|---:|---:|---:|---:|---:|
| 0 | 100 | 100 | 17 | 100 |
| 10 | 100 | 100 | 8 | 100 |
| 20 | 100 | 100 | 0 | 83 |
| 30 | 100 | 92 | 0 | 100 |
| 45 | 100 | 58 | 0 | 42 |
| 60 | 83 | 0 | 0 | 50 |
| 80 | 67 | 0 | 0 | 0 |
| 100 | 75 | 0 | 0 | 0 |

### print contrast

| value | unir 1.2.27 --net on | zxing-cpp | ZXing (Java) | libdmtx |
|---:|---:|---:|---:|---:|
| 0.85 | 100 | 100 | 0 | 100 |
| 0.5 | 100 | 92 | 8 | 100 |
| 0.3 | 100 | 100 | 8 | 100 |
| 0.2 | 100 | 100 | 0 | 92 |
| 0.12 | 100 | 100 | 0 | 100 |
| 0.08 | 92 | 58 | 0 | 58 |
| 0.05 | 8 | 0 | 0 | 0 |

### jpeg quality

| value | unir 1.2.27 --net on | zxing-cpp | ZXing (Java) | libdmtx |
|---:|---:|---:|---:|---:|
| 95 | 100 | 100 | 0 | 100 |
| 75 | 100 | 100 | 0 | 100 |
| 50 | 100 | 100 | 0 | 100 |
| 30 | 100 | 92 | 8 | 100 |
| 20 | 100 | 92 | 8 | 100 |
| 10 | 100 | 92 | 0 | 92 |
| 5 | 100 | 100 | 8 | 75 |

### tilt deg

| value | unir 1.2.27 --net on | zxing-cpp | ZXing (Java) | libdmtx |
|---:|---:|---:|---:|---:|
| 0 | 100 | 100 | 8 | 100 |
| 15 | 100 | 100 | 17 | 100 |
| 30 | 100 | 100 | 0 | 100 |
| 40 | 100 | 100 | 17 | 100 |
| 50 | 100 | 92 | 0 | 92 |
| 60 | 100 | 92 | 0 | 67 |
| 70 | 100 | 8 | 0 | 17 |

### dot gain

| value | unir 1.2.27 --net on | zxing-cpp | ZXing (Java) | libdmtx |
|---:|---:|---:|---:|---:|
| -0.55 | 100 | 75 | 0 | 0 |
| -0.45 | 100 | 83 | 8 | 17 |
| -0.3 | 100 | 100 | 8 | 100 |
| -0.15 | 100 | 100 | 8 | 100 |
| 0 | 100 | 100 | 8 | 100 |
| 0.15 | 100 | 100 | 0 | 100 |
| 0.3 | 100 | 100 | 8 | 100 |
| 0.45 | 100 | 25 | 0 | 83 |
| 0.55 | 100 | 8 | 0 | 50 |
| 0.7 | 100 | 0 | 0 | 0 |

### damage share

| value | unir 1.2.27 --net on | zxing-cpp | ZXing (Java) | libdmtx |
|---:|---:|---:|---:|---:|
| 0 | 100 | 92 | 17 | 100 |
| 0.05 | 100 | 100 | 0 | 92 |
| 0.1 | 92 | 58 | 8 | 58 |
| 0.15 | 58 | 17 | 0 | 0 |
| 0.2 | 17 | 0 | 0 | 0 |
| 0.25 | 0 | 0 | 0 | 0 |
| 0.3 | 0 | 0 | 0 | 0 |

### damage share, no padding

| value | unir 1.2.27 --net on | zxing-cpp | ZXing (Java) | libdmtx |
|---:|---:|---:|---:|---:|
| 0 | 100 | 100 | 8 | 100 |
| 0.03 | 100 | 100 | 0 | 100 |
| 0.05 | 100 | 92 | 8 | 100 |
| 0.1 | 50 | 50 | 0 | 50 |

### cylinder bend deg

| value | unir 1.2.27 --net on | zxing-cpp | ZXing (Java) | libdmtx |
|---:|---:|---:|---:|---:|
| 0 | 100 | 100 | 8 | 100 |
| 30 | 100 | 100 | 0 | 100 |
| 60 | 100 | 100 | 0 | 100 |
| 90 | 100 | 92 | 0 | 67 |
| 120 | 100 | 100 | 0 | 58 |
| 150 | 100 | 100 | 0 | 33 |
| 180 | 100 | 67 | 0 | 0 |

### wave modules

| value | unir 1.2.27 --net on | zxing-cpp | ZXing (Java) | libdmtx |
|---:|---:|---:|---:|---:|
| 0 | 100 | 100 | 8 | 100 |
| 0.25 | 100 | 92 | 0 | 83 |
| 0.5 | 100 | 8 | 0 | 0 |
| 0.75 | 33 | 0 | 0 | 0 |
| 1.0 | 8 | 0 | 0 | 0 |
| 1.5 | 0 | 0 | 0 | 0 |

### crumpled paper modules

| value | unir 1.2.27 --net on | zxing-cpp | ZXing (Java) | libdmtx |
|---:|---:|---:|---:|---:|
| 0 | 100 | 92 | 8 | 100 |
| 0.15 | 100 | 100 | 0 | 83 |
| 0.3 | 75 | 25 | 0 | 8 |
| 0.45 | 8 | 0 | 0 | 0 |
| 0.6 | 0 | 0 | 0 | 0 |
| 0.8 | 0 | 0 | 0 | 0 |

### plastic bag modules

| value | unir 1.2.27 --net on | zxing-cpp | ZXing (Java) | libdmtx |
|---:|---:|---:|---:|---:|
| 0 | 100 | 100 | 0 | 100 |
| 0.25 | 100 | 92 | 17 | 100 |
| 0.5 | 83 | 50 | 0 | 42 |
| 0.75 | 17 | 17 | 0 | 8 |
| 1.0 | 50 | 8 | 0 | 8 |

### inverted (light on dark)

| value | unir 1.2.27 --net on | zxing-cpp | ZXing (Java) | libdmtx |
|---:|---:|---:|---:|---:|
| 0 | 100 | 100 | 8 | 100 |
| 1 | 100 | 100 | 8 | 100 |

