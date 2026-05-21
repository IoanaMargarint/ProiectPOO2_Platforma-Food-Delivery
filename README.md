# Platformă de food delivery

## Tema – Food Delivery
O platformă de food delivery implică mai multe entități diferite care interacționează între ele în mod constant: un client plasează o comandă, un restaurant o pregătește și un curier o livrează. Fiecare dintre ele are un rol bine definit și date proprii. Tocmai de aceea mi s-a părut o temă potrivită pentru proiect — relațiile dintre entități sunt ușor de înțeles și se traduc direct în clase și ierarhii.

## Despre proiect
Aplicația simulează o platformă de livrare mâncare. Există trei tipuri de entități principale în sistem: clienții care plasează comenzi, curierii care le livrează și restaurantele de la care se comandă. Clienții pot plasa comenzi selectând produse din meniul unui restaurant. Comanda este asociată automat cu un curier care se ocupă de livrare. La finalul comenzii, clientul poate lăsa una sau mai multe recenzii. 

Toată interacțiunea cu aplicația se face printr-un meniu interactiv în consolă, care permite adăugarea, afișarea și ștergerea datelor. Proiectul este construit pe module separate, delimitând clar fiecare entitate pentru a permite o gestionare rapidă și sigură a datelor. De asemenea, sistemul este protejat împotriva introducerii de date invalide prin mecanisme de validare și tratare a erorilor (de exemplu, dacă utilizatorul introduce o notă invalidă la recenzie, în afara intervalului 1-5, programul nu se blochează, ci folosește excepții custom pentru a opri acțiunea și a afișa un mesaj de eroare).

---

## Noutăți și Concepte Avansate
Pentru a doua etapă a proiectului, aplicația a fost extinsă și restructurată folosind concepte de C++ Modern. Acum platforma funcționează mult mai aproape de un produs real: își salvează datele automat, gestionează singură memoria și folosește șabloane de proiectare (Design Patterns) pentru o organizare mult mai eficientă a codului.

### 1. Persistența Datelor
Aplicația nu mai pierde informațiile la închidere. Prin integrarea bibliotecii externe `nlohmann/json`, toate datele (utilizatori, restaurante, comenzi, meniuri) sunt salvate automat într-un fișier local (`baza_de_date.json`). La repornirea platformei, sistemul recunoaște și încarcă automat tot istoricul, permițând reluarea activității exact de unde a fost lăsată.

### 2. Gestiunea Memoriei
Sistemul a fost optimizat pentru a rula în siguranță, fără riscul de a bloca memoria calculatorului (memory leaks). Crearea și ștergerea comenzilor, a produselor din coș sau a conturilor se face folosind metode moderne de alocare (smart pointers), care eliberează automat resursele imediat ce acestea nu mai sunt necesare.

### 3. Gestionarea Centralizată a Listelor
Pentru a menține datele organizate și sigure, toate listele din aplicație (clienți, comenzi, restaurante) sunt administrate printr-un depozit universal (clasa template Repository<T>). Acest lucru garantează că adăugarea, ștergerea și afișarea elementelor funcționează uniform și fără erori pentru absolut toate secțiunile platformei.

### 4. Sistem de Notificări în Timp Real
Platforma beneficiază acum de un sistem inteligent de alerte (bazat pe arhitectura *Observer*). Când administratorul schimbă statusul unei comenzi (de exemplu: "Gata de preluare"), aplicația trimite automat notificări live atât către clientul care așteaptă mâncarea, cât și către curierul alocat pentru livrare.

### 5. Calcul Dinamic pentru Reduceri (Discount)
A fost introdus un sistem flexibil pentru aplicarea reducerilor de preț. Printr-o funcție de procesare rapidă, aplicația poate scana întregul coș de cumpărături al unei comenzi și aplică instantaneu un discount procentual tuturor produselor, recalculând suma totală de plată în timp real.

### 6. Instanțiere Inteligentă și Control Centralizat
Aplicația folosește clasa Meniu ca un punct central de control (Singleton), asigurându-se că programul rulează o singură instanță de meniu și că listele de date nu se încurcă între ele. De asemenea, la citirea fișierului de salvare, aplicația folosește mecanismul Factory: citește cuvântul „client” sau „curier” din JSON și știe automat ce fel de cont trebuie să construiască pe loc în memorie.
