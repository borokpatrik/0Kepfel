# Setup – Visual Studio + OpenCV projekt (ZH előtt 5 perc!)

> Forrás: a saját órai projekted (`infok/kepfeldolgozas-main/kepfeld/kepfeld.vcxproj`) és a tanári sablon (`infok/elearning/egyeb/Kepfeld.zip`).
> Géptermi gépen az OpenCV itt van: **`C:\Programs\opencv\build`** (verzió **5.0.0** → a lib neve `opencv_world500`).
> Ha a VS regisztrációt kér (géptermi fiók): az e-learning „Általános” szekciójában van megadva.

---

## 1. Leggyorsabb: a kész sablon

1. `infok/elearning/egyeb/Kepfeld.zip` kibontása (pl. `C:\zh\`), vagy a saját `kepfeld` projekt mappád átmásolása.
2. `Kepfeld.sln` megnyitása.
3. Fent a toolbaron: **Debug** és **x64** legyen kiválasztva (a beállítások csak a Debug|x64-re vannak megadva!).
4. `main.cpp` tartalmát cseréld le, **F5** (futtatás debuggerrel) vagy **Ctrl+F5** (debugger nélkül).

Ha fut a sablon → kész, nem kell semmit beállítani.

---

## 2. Új projekt kézzel

1. **File → New → Project → Console App (C++)** → név, hely → Create.
2. Toolbar: **Debug | x64**.
3. Solution Explorer → projekt jobb klikk → **Properties**. Fent: *Configuration: Debug*, *Platform: x64*.

| Hol (Properties) | Mit | Érték |
|---|---|---|
| C/C++ → General → **Additional Include Directories** | hol vannak a `.hpp` fejlécek | `C:\Programs\opencv\build\include` |
| Linker → General → **Additional Library Directories** | hol vannak a `.lib` fájlok | `C:\Programs\opencv\build\x64\vc16\lib` |
| Linker → Input → **Additional Dependencies** | melyik lib kell (elejére írd, `;`-vel) | Debug: **`opencv_world500d.lib`** (a `d` = debug!) · Release: `opencv_world500.lib` |
| C/C++ → Language → C++ Language Standard | opcionális | ISO C++20 (`stdcpp20`) – a sablonban így van; `std::format`-hoz kell |
| Linker → System → SubSystem | | Console |

4. **Apply → OK**.

> A `vc16` mappanév az OpenCV build-é (VS 2019-es fordító), újabb VS-sel is működik. Ha nálad más a mappa: nézd meg Intézőben, mi van a `C:\Programs\opencv\build\x64\` alatt (pl. `vc17`), és a lib nevét a `lib` mappában (`opencv_world4xx(d).lib` → a szám a verzió).

### DLL (futáskor)
A program futáskor az `opencv_world500d.dll`-t keresi (`C:\Programs\opencv\build\x64\vc16\bin`). A géptermi gépen ez a PATH-ban van (a sablonban sincs külön beállítva). Ha mégis hiányzik („*The code execution cannot proceed because opencv_world500d.dll was not found*”):
- Properties → **Debugging → Environment**: `PATH=C:\Programs\opencv\build\x64\vc16\bin;%PATH%`
- vagy másold a `.dll`-t az `.exe` mellé (`x64\Debug\`).

---

## 3. Saját fájlok (histo.h / histo.cpp) hozzáadása

1. Másold a `histo.h` és `histo.cpp` fájlt a projekt mappájába (ahol a `main.cpp` van). Forrás: `infok/elearning/kodok/Gyakorlat_-_Képjavítás/` vagy `infok/kepfeldolgozas-main/`.
2. Solution Explorer: **Header Files** jobb klikk → *Add → Existing Item…* → `histo.h`.
3. **Source Files** jobb klikk → *Add → Existing Item…* → `histo.cpp`.
4. `main.cpp`-be: `#include "histo.h"` (idézőjel, nem `<>`).

Ha a `histo.cpp` kimarad a projektből → linker hiba: `LNK2019: unresolved external symbol ... Histo::showHisto`.

> Egy projektben **csak egy `main()`** lehet! Ha több feladat-.cpp-t adsz hozzá, a többiben nevezd át (`main_f2()`), vagy vedd ki a projektből (jobb klikk → *Exclude From Project*).

---

## 4. Képek helye (munkakönyvtár)

- VS-ből indítva a munkakönyvtár a **projekt mappája** (ahol a `.vcxproj` van) → ide másold a képeket, és elég `imread("cat3.jpg")`.
- A `.exe`-t közvetlenül indítva a munkakönyvtár az `.exe` mappája.
- Biztos megoldás: abszolút út, **perjellel**: `imread("C:/zh/kepek/cat3.jpg")` (vagy `\\` dupla backslash).
- Ékezetes útvonal (pl. `Küszöbölés`) gondot okozhat → ékezet nélküli mappába tedd a képeket.
- Az `imwrite` is a munkakönyvtárba ment.

---

## 5. Gyakori setup-hibák

| Hiba | Ok / javítás |
|---|---|
| `cannot open source file "opencv2/core.hpp"` (E1696 / C1083) | Include Directories hiányzik, vagy rossz Configuration/Platform-ra állítottad (Win32 helyett x64!) |
| `LNK2019 unresolved external symbol cv::imread…` | Additional Dependencies / Library Directories hiányzik, vagy Debug-ban a `d` nélküli lib van |
| `LNK1104 cannot open file 'opencv_world500d.lib'` | rossz lib mappa vagy rossz verziószám a névben |
| `.dll was not found` futáskor | DLL nincs a PATH-ban → 2. pont, DLL |
| fut, de `!_src.empty()` assert / üres ablak | a kép nincs a munkakönyvtárban → 4. pont |
| `LNK2005 main already defined` | két `.cpp`-ben is van `main()` |
| Win32-re fordít | toolbaron állítsd **x64**-re |
| assert ablak („Debug Error! abort() has been called”) | **Retry** → a Call Stack mutatja a hibás sort; a konzolban az OpenCV hibaüzenet olvasható |

---

## 6. Include-sablon

```cpp
#include <iostream>
#include <opencv2/core.hpp>     // Mat, Scalar, Rect, Point, alapműveletek
#include <opencv2/highgui.hpp>  // imread, imshow, imwrite, waitKey, createTrackbar, VideoCapture
#include <opencv2/imgproc.hpp>  // cvtColor, threshold, szűrők, morfológia, Sobel/Canny, kontúrok
// #include <opencv2/opencv.hpp> // MINDEN egyben (lassabb fordítás, de nem kell gondolkodni)
// #include "histo.h"            // tanári hisztogram-rajzoló (ld. 3. pont)
using namespace std;
using namespace cv;
```
