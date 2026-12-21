# HUST PGM Processor

Chuong trinh C xu ly anh xam dinh dang PGM (`P2` ASCII va `P5` nhi phan).

## Thanh vien nhom
- Đào Hải Nam - 202616195 (`memory.c`, `main.c`, quan ly repo)
- Phan Văn Thịnh - 202620045 (`io.c`)
- Hoàng Trung Hiếu - 202611669 (`transform.c`)
- Đỗ Văn Hải - 202614770 (test / tai lieu)

## Bien dich
- Windows (MinGW / MSYS2): `mingw32-make clean && mingw32-make`
- Linux / macOS: `make clean && make`
- Hoac truc tiep: `gcc -Wall -Wextra -g -Iinclude src/*.c -o pgm_tool.exe -lm`

## Su dung
```text
./pgm_tool <input.pgm> <output.pgm> <op> [tham_so]
```

Cac phep bien doi `<op>`:
- `flip-h` : lat ngang
- `flip-v` : lat doc
- `rot-cw` : xoay 90 do cung chieu kim dong ho
- `rot-ccw` : xoay 90 do nguoc chieu kim dong ho
- `invert` : dao am ban
- `bright <delta>` : tang/giam do sang (so nguyen, vd `30`, `-30`)
- `contrast <factor>` : chinh do tuong phan (so thuc, vd `1.2`)
- `blur` : lam mo trung binh 3x3
- `sobel` : phat hien bien Sobel

## Vi du
```powershell
.\pgm_tool.exe samples\sample_grayscale.pgm out_sobel.pgm sobel
.\pgm_tool.exe samples\test_p2.pgm out_flip.pgm flip-h
```
