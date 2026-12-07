# Aufgabe: Smart Pointers

**Szenario:** Ein kleines Mitarbeiter-/Team-Modell. Ein `Team` besitzt seine Mitglieder gemeinsam mit anderen, jedes Mitglied kennt sein Team nur, ohne es zu besitzen. Außerdem besitzt jede Person exklusiv ihren Ausweis.

## Vorgegebener Code

```cpp
#include <iostream>
#include <memory>
#include <vector>
#include <string>

struct Badge {                                   // Ausweis
    int id;
    Badge(int i) : id(i) { std::cout << "Badge " << id << " created\n"; }
    ~Badge()             { std::cout << "Badge " << id << " deleted\n"; }
};

struct Team;                                     // Vorwärtsdeklaration

struct Person {
    std::string name;
    /* (A) */ badge;                             // alleinige Besitzerin des Ausweises
    /* (B) */ team;                              // kennt ihr Team, besitzt es nicht
    Person(std::string n, int badgeId) : name(n) {
        /* (C) */                                // badge erzeugen
    }
    ~Person() { std::cout << "Person " << name << " deleted\n"; }
};

struct Team {
    std::string name;
    /* (D) */ members;                           // Team besitzt seine Mitglieder (Vektor)
    Team(std::string n) : name(n) {}
    ~Team() { std::cout << "Team " << name << " deleted\n"; }
};

void join(/* (E) */ t, /* (F) */ p) {            // t, p: Smart Pointer als Parameter
    /* (G) */                                    // p zu t->members hinzufügen
    /* (H) */                                    // p->team auf t setzen
}

int main() {
    std::shared_ptr<Team> team = std::make_shared<Team>("Dev");         // Team "Dev" erzeugen
    std::shared_ptr<Person> anna = std::make_shared<Person>("Anna", 1); // Person "Anna", Badge 1 erzeugen
    join(team, anna);

    {
        std::shared_ptr<Person> ersatz = anna;                          
        std::cout << "Count: " << anna.use_count() << "\n";             // (N)
    }
    std::cout << "Count: " << anna.use_count() << "\n";                 // (O)

    team = nullptr;                                                     // (P)
    std::cout << "-- ende --\n";
}
```

## Aufgaben

### 1. Lückentext zum Ankreuzen

Kreuze für jede Lücke **(A)** bis **(H)** genau **eine** Antwort an.

**(A)** Ausweis, alleinige Besitzerin

* \[ \] `std::shared_ptr<Badge>`
* \[ \] `std::unique_ptr<Badge>`
* \[ \] `std::weak_ptr<Badge>`

**(B)** Team, nur kennen, nicht besitzen

* \[ \] `std::shared_ptr<Team>`
* \[ \] `std::weak_ptr<Team>`
* \[ \] `std::unique_ptr<Team>`

**(C)** Auweis erzeugen

* \[ \] `badge = std::make_shared<Badge>(badgeId);`
* \[ \] `badge = new Badge(badgeId);`
* \[ \] `badge = std::make_unique<Badge>(badgeId);`

**(D)** Mitglieder des Teams

* \[ \] `std::vector<std::unique_ptr<Person>>`
* \[ \] `std::vector<std::shared_ptr<Person>>`
* \[ \] `std::vector<std::weak_ptr<Person>>`

**(E)** Parameter t (Team)

* \[ \] `std::weak_ptr<Team>`
* \[ \] `std::unique_ptr<Team>`
* \[ \] `std::shared_ptr<Team>`

**(F)** Parameter p (Person)

* \[ \] `std::shared_ptr<Person>`
* \[ \] `std::unique_ptr<Person>`
* \[ \] `std::weak_ptr<Person>`

**(G)** p zu den Mitgliedern hinzufügen

* \[ \] `t->members = p;`
* \[ \] `t->members.push_back(p);`
* \[ \] `p->members.push_back(t);`

**(H)** Team von p setzen

* \[ \] `t->team = p;`
* \[ \] `p->team = t.get();`
* \[ \] `p->team = t;`

### 2. Ausgabe

a) Welche Werte werden bei **(N)** und **(O)** ausgegeben?

b) Was passiert bei **(P)** `team = nullptr;`? Was wird gelöscht, was nicht, und warum? Gib die Reihenfolge der Ausgaben an, die bis `-- ende --` erscheinen (inklusive der Ausgaben nach `-- ende --`, wenn `main` endet).

### 3. Verständnisfragen

a) Warum darf `Person::team` kein `shared_ptr<Team>` sein? Welches Problem entstünde? Benutze den Begriff *zirkuläre Abhängigkeit*.

b) Wie greifst du in `Person` sicher auf das Team zu, wenn `team` ein `weak_ptr` ist? Schreibe die eine Zeile Code und erkläre, was passiert, wenn das Team schon gelöscht wurde.

c) Warum kompiliert `auto b = p->badge;` nicht, wenn `badge` ein `unique_ptr` ist?

---

## Lösung

### Aufgabe 1

| Lücke | Richtige Antwort | Begründung |
| --- | --- | --- |
| (A) | `std::unique_ptr<Badge>` | Exklusiver  Besitz = unique_ptr. |
| (B) | `std::weak_ptr<Team>` | Kein Besitz = weak_ptr; verhindert zirkuläre Abhängigkeit. |
| (C) | `badge = std::make_unique<Badge>(badgeId);` | make_unique passt zu unique_ptr;  |
| (D) | `std::vector<std::shared_ptr<Person>>` | Das Team besitzt die Mitglieder gemeinsam mit anderen = shared_ptr. |
| (E) | `std::shared_ptr<Team>` | Besitz soll geteilt werden; weak_ptr hat kein ->, unique_ptr ist nicht kopierbar. |
| (F) | `std::shared_ptr<Person>` | Gleiche Überlegung wie bei (E): shared_ptr. |
| (G) | `t->members.push_back(p);` | members ist ein Vektor in Team; Elemente werden mit push_back angehängt. |
| (H) | `p->team = t;` | Ein weak_ptr kann aus einem shared_ptr zugewiesen werden, nicht aus einem rohen Zeiger. |

### Aufgabe 2

**a)** (N) → `Count: 3` (`anna`, `ersatz` und der Eintrag in `team->members`). (O) → `Count: 2`, da `ersatz` am Blockende zerstört wird.

**b)** Das Team hat nur einen Besitzer (`team` in `main`). Mit `team = nullptr` sinkt der Zähler auf 0, das Team wird gelöscht. Dabei wird auch der Vektor `members` zerstört, der Zähler von Anna sinkt von 2 auf 1. Anna lebt weiter, da `anna` in `main` noch auf sie zeigt. Ausgabe:

```
Team Dev deleted
-- ende --
Person Anna deleted
Badge 1 deleted
```


### Aufgabe 3

**a)** Team besitzt Person (`shared_ptr` im Vektor), Person besäße Team (`shared_ptr`) → beide halten sich gegenseitig am Leben, die Zähler fallen nie auf 0, Speicherleck (*zirkuläre Abhängigkeit*). `weak_ptr` bricht den Kreis, da er nicht besitzt.

**b)** `std::shared_ptr<Team> t = team.lock();` Ist das Team schon gelöscht, liefert `lock()` einen `nullptr`, deshalb vor der Benutzung `if (t) { ... }` prüfen.

**c)** Ein `unique_ptr` darf nicht kopiert werden, da er exklusiven (alleinigen) Besitz garantiert – sonst gäbe es plötzlich zwei Besitzer desselben Objekts.