📘 Masterclass Počítačovej Grafiky (Kompletný Kurz)
1. Rendering Pipeline (Ako vzniká obraz)
Teória

 Grafická karta spracováva dáta v krokoch (pipeline). Nevidí „strom“, vidí len body (vertexy), ktoré spája do trojuholníkov.

Vertex Shader: Zoberie 3D bod zo sveta a vypočíta, kde bude na 2D obrazovke.

Rasterizácia: Zistí, ktoré pixely trojuholník zakrýva.

Fragment Shader: Vypočíta farbu každého pixelu (svetlo, tieň, textúra).

Tvoj Kód (shaders/lighting.vert) – OpenGL Shading Language
// Vstup: Surové dáta z modelu (Local Space)
layout(location = 0) in vec3 aPos; 

// Výstup: Dáta posielané ďalej do Fragment Shaderu
out vec3 vWorldPos;

void main() {
    // Transformácia: Local -> World -> View -> Clip Space
    // Toto je kľúčový riadok, ktorý "sploští" 3D svet na 2D monitor
    gl_Position = projectionMatrix * viewMatrix * modelMatrix * vec4(aPos, 1.0);
    
    // Posielame pozíciu vo svete pre výpočet svetla vo Fragment Shaderi
    vWorldPos = (modelMatrix * vec4(aPos, 1.0)).xyz;
}

2. Matice a Homogénne Súradnice
Teória

Prečo používame vec4 (4 čísla), keď žijeme v 3D (3 čísla)?

Aby sme mohli robiť posun (transláciu) pomocou násobenia maticou.

Posledná zložka W (štvrté číslo) nám to umožňuje.

Ak W = 1.0, je to bod (dá sa posúvať).

Ak W = 0.0, je to vektor (smer, posun naň nemá vplyv).

Tvoj Kód (src/Translation.cpp) – C++
// Vytvorenie matice posunu
glm::mat4 Translation::matrix() const {
    // glm::translate vytvorí 4x4 maticu, kde v poslednom stĺpci je vektor posunu
    return glm::translate(glm::mat4(1.0f), translation_); 
}

3. Perspektíva (Prečo sú veci v diaľke malé)
Teória

Ako spraviť 3D efekt na plochom monitore?

Projekčná matica skopíruje hĺbku Z do zložky W.

GPU potom automaticky (po Vertex Shaderi) vydelí všetky súradnice číslom W.

Vzorec:

Xscreen=X/W
X
screen
	​

=X/W

Čím väčšie W (vzdialenosť), tým menšie súradnice na obrazovke → objekt vyzerá menší.

Tvoj Kód (src/Camera.cpp) – C++
glm::mat4 Camera::projectionMatrix() const {
    // Generuje maticu, ktorá zariadi perspektívne delenie
    // fovDeg_: Uhol záberu (Zoom)
    // 0.1f, 100.0f: Odkiaľ pokiaľ vidíme (Near & Far plane)
    return glm::perspective(glm::radians(fovDeg_), aspect_, 0.1f, 100.0f);
}

4. Osvetlenie (Phongov Model)
Teória

Svetlo sa skladá z troch zložiek:

Ambient: Základné všadeprítomné svetlo (aby nebola v tieni úplná čierna).

Diffuse: Matné svetlo. Závisí od uhla dopadu lúčov. Počíta sa cez skalárny súčin (dot).

Specular: Odlesk („prasiatko“). Závisí od toho, či sa svetlo odrazilo priamo do kamery.

Tvoj Kód (shaders/phong.frag) – OpenGL Shading Language
void main(){
    vec3 N = normalize(vWorldNorm); // Normála (kolmica na povrch)
    vec3 L = normalize(lightPosition - vWorldPos); // Smer k svetlu
    vec3 V = normalize(viewPosition - vWorldPos); // Smer k oku
    vec3 R = reflect(-L, N); // Kam sa svetlo odrazí

    // 1. Diffuse: max(0, cos uhla)
    float diff = max(dot(N, L), 0.0);

    // 2. Specular: Umocnenie na 32.0 robí odlesk malým a ostrým
    float spec = pow(max(dot(R, V), 0.0), 32.0);

    // Finálny mix farieb
    fragColor = vec4(amb + diff * col + spec * vec3(1.0), 1.0);
}

5. Textúry a UV Mapovanie
Teória

Ako „zabaliť“ 3D objekt do 2D obrázka (napr. tráva, tvár Shreka)?
Používame UV súradnice od (0, 0) po (1, 1).

Interpolácia: GPU vyhladzuje farby medzi pixelmi obrázka.

Tiling (Dlaždice): Ak chceme textúru opakovať na veľkej ploche, použijeme fract(), ktorá vráti len desatinnú časť súradnice.

Tvoj Kód (shaders/phong.frag) – OpenGL Shading Language
if (useTexture != 0) {
    // fract() zabezpečí opakovanie (napr. UV 5.5 -> 0.5)
    vec2 tiledUV = fract(vUV); 
    // texture() vytiahne farbu z obrázka na danej súradnici
    col *= texture(textureUnitID, tiledUV).rgb;
}

6. Kamera a Pohyb
Teória

Kamera sa v skutočnosti nehýbe, my hýbeme celým svetom opačným smerom.
Aby sme vedeli ísť „doprava“ (strafe), musíme poznať smer kolmý na náš pohľad.

Vektorový súčin (Cross Product):

Right=Front×Up
Right=Front×Up

Pravidlo pravej ruky:
Ukazovák dopredu, prostredník hore → palec ukazuje doprava.

Tvoj Kód (src/Controller.cpp) – C++
// W - Pohyb v smere pohľadu (Front)
if (glfwGetKey(win, GLFW_KEY_W) == GLFW_PRESS) 
    cam.moveForward(speed * dt);

// D - Pohyb do strany (Right) - vnútri Camera.cpp sa použije cross product
if (glfwGetKey(win, GLFW_KEY_D) == GLFW_PRESS) 
    cam.moveRight(speed * dt);

7. Scénický Graf (Hierarchia)
Teória

Objekty môžu mať rodičov. Dieťa dedí pohyb rodiča.

Pozícia Mesiaca = Pozícia Slnka + Pozícia Zeme + Orbit Mesiaca.

Poradie matíc pre planétu:

Rotate (orbit okolo Slnka)

Translate (posun na polomer dráhy)

Rotate (spin okolo vlastnej osi)

Tvoj Kód (src/SolarSystem.cpp) – C++
// 1. Získame pozíciu rodiča (Slnka/Zeme) z jeho matice
glm::vec3 parentPos = glm::vec3(p.parent->modelMatrix[3]);

// 2. Vypočítame pozíciu na orbite
glm::vec3 orbitPos = glm::vec3(cos(angle)*R, 0, sin(angle)*R);

// 3. Zložíme maticu: Najprv posun na miesto, potom rotácia
glm::mat4 M(1.0f);
M = glm::translate(M, parentPos + orbitPos); 
M = glm::rotate(M, p.spinAngle, glm::vec3(0, 1, 0)); 

8. Interakcia (Picking)
Teória

Ako premeniť kliknutie myšou (2D X, Y) na výber objektu v 3D?

Metóda Stencil: Každý objekt má svoje ID.
Pri kreslení sa toto ID zapíše do neviditeľného obrázka (Stencil Buffer).
Pri kliknutí len prečítame číslo na pixeli pod myšou.

Tvoj Kód (src/TargetGame.cpp) – C++
// 1. Prepočítaj súradnice myši na pixely
int px = ...; 
int py = ...;

// 2. Prečítaj ID objektu z GPU (Stencil Index)
glReadPixels(px, ry, 1, 1, GL_STENCIL_INDEX, GL_UNSIGNED_INT, &index);

// 3. Ak index > 0, trafili sme objekt
if (index > 0) {
    DrawableObject* hit = config_.scene->objectAt(index - 1);
    handleHit(hit);
}

9. "Boss Fight" Lekcie (Časté chyby)
Poradie transformácií

Translate → Rotate
= Objekt obieha (veľký kruh), ale netočí sa okolo osi.

Rotate → Translate
= Objekt stojí na mieste a točí sa (ako vŕtačka).

Správne: 

Rotate (Orbit)→Translate→Rotate (Spin)
Rotate (Orbit)→Translate→Rotate (Spin)
Normály pri škálovaní

Ak objekt sploštíme (Scale), normály sa pokriví a svetlo bude zlé.

Riešenie: Použiť transpose(inverse(modelMatrix)) pre normály v shadery.
Tým sa normály „opravia“ späť do kolmého stavu.

Picking nefunguje

Ak sa objekt vykreslí, ale nedá sa naň kliknúť, pravdepodobne sme zabudli povedať GPU, aby zapísalo jeho ID.

Chýbajúci príkaz pred vykreslením objektu:

glStencilFunc(GL_ALWAYS, ID, 0xFF);