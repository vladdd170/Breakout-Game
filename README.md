# Custom Paddle Breakout

Un joc arcade 2D dezvoltat in C++ si OpenGL, care aduce o inovatie clasicului Breakout: jucatorul isi construieste propria paleta inainte de a incepe nivelul. Proiectul demonstreaza o arhitectura curata de separare intre logica jocului si randare, fizica 2D personalizata si efecte vizuale dinamice.

## Descriere Proiect

Jocul este impartit in doua stari distincte:
1.  **Builder Mode (Meniu):** O interfata tip grid unde jucatorul deseneaza forma paletei folosind blocuri. Exista validari stricte pentru a asigura ca forma este jucabila (conexa si solida).
2.  **Game Mode (Joc):** Nivelul propriu-zis de Breakout, unde jucatorul foloseste paleta creata pentru a distruge un zid de caramizi colorate.

## Functionalitati Cheie

### Arhitectura si Design
* **State Management System:** Tranzitie fluida intre meniul de constructie si jocul propriu-zis.
* **Logica Decuplata:** Separare completa intre logica de joc (`Tema1joc`) si motorul de randare (`Tema1`), facilitand mentenanta si debugging-ul.

### Gameplay si Fizica
* **Custom Paddle Builder:** Sistem drag-and-drop pentru plasarea blocurilor in grid.
* **Algoritm de Validare:** Verifica automat daca paleta construita este un dreptunghi solid si daca respecta proportiile necesare.
* **Coliziuni Avansate:** Implementare matematica pentru detectia coliziunilor Cerc vs AABB (Axis-Aligned Bounding Box).
* **Fizica Mingii:** Calcularea vectorilor de reflexie la impactul cu peretii, paleta si caramizile. Logica de tip "Pong" pentru controlul unghiului mingii in functie de punctul de impact pe paleta.

### Efecte Vizuale si Polish
* **Sistem de Particule:** Generarea unei explozii de particule colorate influentate de gravitatie la distrugerea unei caramizi.
* **Camera Shake:** Efect de tremurat al ecranului la impact pentru un feedback vizual puternic.
* **Caramizi Dinamice:** Caramizile au HP (viata) variabil. Culoarea lor se schimba dinamic pe masura ce sunt lovite, indicand rezistenta ramasa.

### Interfata (UI)
* **Sistem de Scor si Vieti:** Afisare in timp real a progresului folosind un Text Renderer personalizat.
* **Scalare UI:** Elementele de text si grid-ul se adapteaza corect la redimensionarea ferestrei sau Fullscreen.

## Controale

### In Meniu (Builder Mode)
* **Mouse Click Stanga (Drag):** Plaseaza blocuri gri pentru a construi paleta.
* **Mouse Click Dreapta:** Sterge un bloc plasat.
* **Click pe Triunghiul Verde:** Start Joc (disponibil doar daca forma paletei este valida).

### In Joc (Breakout Mode)
* **Tastele SAGETI Stanga / Dreapta:** Muta paleta pe orizontala.
* **Tasta SPACE:** Lanseaza mingea de pe paleta la inceputul rundei.

## Detalii Tehnice
* **Limbaj:** C++
* **API Grafic:** OpenGL (Core Profile)
* **Shader Language:** GLSL
* **Librarii:** GLEW, GLFW, GLM, FreeType (pentru text)

## Structura Caramizilor (Health System)
Nivelul este generat procedural cu 5 randuri de caramizi, fiecare avand rezistenta diferita:
* **Portocaliu:** 5 Lovituri
* **Galben:** 4 Lovituri
* **Rosu:** 3 Lovituri
* **Verde:** 2 Lovituri
* **Albastru:** 1 Lovitura
