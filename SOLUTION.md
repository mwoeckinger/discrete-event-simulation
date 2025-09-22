# Übung 1 - Lösung

## 1. Discrete Event Simulation (src/des)

### Lösungsidee
Ich habe den objektorientierten Ansatz mit einem abstrakten Event und konkret davon abgeleiteten Eventklassen gewählt.
Des weiteren habe ich mich an Smart-Pointern versucht, um keine Speicherlecks zu produzieren. Ich habe mich für unique_ptr entschieden, da die Events nur einmal in der Queue sind und danach nicht mehr benötigt werden. Somit ist der unique_ptr die richtige Wahl, da er die Ownership des Objekts übernimmt und es automatisch freigibt, wenn es nicht mehr benötigt wird.

**Übersicht der Klassen:**
- `Event`: abstrakte Basisklasse für Events, jedes Event muss von dieser Klasse abgeleitet werden
- `Simulator`: Klasse, die die Simulation durchführt, völlig losgelöst von der konkreten Eventimplementierung und der Anzahl der Events sowie der Problemdomäne
- `Entity`: Klasse, die die Problemdomäne repräsentiert, in diesem Fall ein einfacher Zähler. Ich wollte den Buffer, Zufallsgenerator, etc. nicht im Simulator oder Hauptprogramm haben, da der Siumulator möglichst generisch sein soll und auch mit anderen Problemdomänen (z.B. Aufzugproblem) funktionieren soll.
  - In der realen Welt könnte dies ein Auto, ein Flugzeug, ein Prozess oder ein anderes Objekt sein, das sich durch die Simulation bewegt. Die konkreten Events sind dann die Ereignisse, die auf dieses Objekt einwirken und eng mit Entity gekoppelt.
- `ProducerEvent`: Event, das Vorgänge in der Entity auslöst. In diesem Fall wird der Zähler erhöht. Gilt nur für die konkrete Problemdomäne.
- `ConsumerEvent`: Event, das Vorgänge in der Entity auslöst. In diesem Fall wird der Zähler verringert. Gilt ebenfalls nur für die konkrete Problemdomäne.

**Testklassen:**
- `SingleEvent`: Nur ein einzelnes konkretes Event, das eine bestimmte Funktion ausführt.
- `SchedulingEvent`: Event, das in der Ausführung ein bestimmtes anderes Event auslöst.
- `VariableEvent`: Event, das eine API bereitstellt, um die Art des nächsten Events mitzugeben, welches dann auzsgelöst wird. Es können beliebige Arten von Events entgegennehmen.

**Anmerkung:**
Zu den Klassen Event, SImulator, SingleEvent, SchedulingEvent, VariableEvent:
 Ich habe sie nicht in .h und .cpp aufgeteilt, da die Klasse ohnehin sehr klein ist und es in dem Fall (für meinen Geschmack) die Lesbarkeit eher verschlechtern würde.

####  **`class Event`**
Abstrakte Basisklasse für Events. Jedes Event muss von dieser Klasse abgeleitet werden.

**`Constructor`:**
```cpp
    explicit Event(int t, Simulator& sim) : timestamp(t), sim(sim)  {}
```
- `t`: Zeitpunkt, zu dem das Event ausgeführt werden soll
- `sim`: Referenz auf den Simulator, um nächste Events zu planen

**`Destructor`:**
```cpp
    virtual ~Event() = default;
```
Auch wenn der Destruktor leer ist, ist es wichtig, dass er virtuell ist, damit die richtige Implementierung aufgerufen wird. Sonst würde nur der Basisklassendestruktor aufgerufen. Das ist im konkreten Fall zwar egal, da im Destruktor nichts zu tun ist, jedoch könnte es einmal sein, dass in einer abgeleiteten Klasse etwas aufgeräumt werden muss.

**`operator >`:**
```cpp
    [[nodiscard]] bool operator>(const Event& other) const {
        return timestamp > other.timestamp;
    }
```
Vergleichsoperator, um Events nach Zeitpunkt zu sortieren.

**`get_time`:**
```cpp
    [[nodiscard]] int get_time() const {
        return timestamp;
    }
```
Getter für den geplanten Zeitpunkt des Events.

**`execute`:**
```cpp
    virtual void execute() = 0;
```
Reine virtuelle Methode, die in den abgeleiteten Klassen implementiert werden muss. Sie führt die eigentliche Aktion des Events aus.

####  **`class Simulator`**
Klasse, die die Simulation durchführt, völlig losgelöst von der konkreten Eventimplementierung und der Anzahl der Events sowie der Problemdomäne. ICh habe es als richtig empfunden, dass der Simulator nichts ober die Problemstellung und die Events weiß. Er ist nur für die Abarbeitung der Events in der richtigen Reihenfolge zuständig.


**Datenstruktur:**
```cpp
  std::priority_queue<std::unique_ptr<Event>, std::vector<std::unique_ptr<Event>>, EventComp> eq;
```
Priority Queue, um die Events nach Zeitpunkt zu sortieren. Die Klasse `EventComp` ist ein Funktor, der den Vergleichsoperator für die Events bereitstellt. Ich habe mich für eine Implementierung mit unique_ptr entschieden, da dann keine Speicherverwaltung notwendig

**`Constructor/Destructor`:**
Standardkonstruktor und Destruktor, da keine speziellen Initialisierungen oder Aufräumarbeiten nötig sind.

**`pause`, `resume`, `stop`:**
```cpp
  void pause() {paused = true; std::cout << "Simulation paused\n";}

  void stop() {stopped = true; std::cout << "Simulation stopped\n";}

  void resume() {paused = false; std::cout << "Simulation resumed\n";}
```
Methoden, um die Simulation zu pausieren, fortzusetzen oder zu stoppen. Sie setzen nur die entsprechenden Flags und geben eine Meldung aus. Pause und Resume werden von mir nicht gebraucht, könnten aber von Events aufgerufen werden, die eventuell auf Benutzereingaben warten oder auf andere Simulatoren reagieren müssen.

**`is_paused`, `is_stopped`:**
```cpp
  [[nodiscard]] bool is_paused() const {return paused;}

  [[nodiscard]] bool is_stopped() const {return stopped;}
```
Getter für die Flags, um von außen zu prüfen, ob die Simulation pausiert oder gestoppt ist.

**`add_event`:**
```cpp
  void add_event(std::unique_ptr<Event> event) {
    if (event) {
      eq.push(std::move(event));
    } else {
      std::cerr << "Error: Attempted to schedule a null event!\n";
    }
  }
```
Methode, um ein Event in die Queue einzufügen. Es wird ein unique_ptr übergeben, der in die Queue verschoben wird. Es wird geprüft, ob das Event gültig ist. Die Ownership des Events wird an die Queue übergeben, also muss der Aufrufer das Event nicht mehr freigeben.

**`step`:**
```cpp
  void step() {
    if (!eq.empty()) {
      currentTime = eq.top()->get_time();
      eq.top()->execute();
      eq.pop();
    } else {
      std::cout << "Queue empty\n";
      stop();
    }
  }
```
Hier wird, falls die Queue noch nicht leer ist, die Zeit des nächsten Events geholt und das Event ausgeführt. Danach wird das Event aus der Queue entfernt. Wenn die Queue leer ist, wird die Simulation gestoppt.
Hier m,uss man aufpassen dass man das Event nicht mit zb `auto e = eq.top();` holt und dann ausführt, da es dann nicht mehr in der Queue ist und der unique_ptr ungültig wird. Somit kann pop() nicht mehr aufgerufen werden bzw crasht.

**`run`:**
```cpp
  void run() {
    while (!is_paused() && !is_stopped()) {
      step();
    }
  }
```
Methode, um die Simulation zu starten. Solange die Simulation nicht pausiert oder gestoppt ist, wird die Methode `step` aufgerufen und das näschste Event ausgeführt.

#### **`class Entity`:**
Die EntityKlasse hält eine Referenz auf den Simulator um z.B. die aktuell simulierte Zeit zu bekommen.
Weiters hat sie einen buffer, der von capacitx begrenzt wird. Es werden auch die Anzhahl der produzierten und konsumierten Elemente gespeichert, sowie die nötige Anzahl die insgesamt konsumiert werden soll.

Ein Zufallsgenerator der in dem Fall mit einer Mersenne Twister Engine implementiert ist, regelt die simulierte Zeit zwischen dem nächsten Produienten/Konsumenten und die Anzahl der produzierten/konsumierten Elemente. (Ich habe auch diese dynamisch gemachrt, da sonst Consumer- und ProducerEvent ziemlich synchron produzieren/konsumieren würden).

**`Constructor`:**
```cpp
    Entity(Simulator& simulation, int cap, int maxCons);
```
- `simulation`: Referenz auf den Simulator
- `cap`: Kapazität des Buffers
- `maxCons`: Anzahl der Elemente, die insgesamt konsumiert werden sollen

**Destructor:** default

**`is_full`, `is_empty`:**
```cpp
    [[nodiscard]] bool is_full() const;
    [[nodiscard]] bool is_empty() const;
```
Getter, um zu prüfen, ob der Buffer voll oder leer ist.

**`get_products_consumed`, `get_max_consumed`, `get_buffer`**
```cpp
    [[nodiscard]] int get_products_consumed() const;
    [[nodiscard]] int get_max_consumed() const;
    [[nodiscard]] int get_buffer() const;
```
Getter für die Anzahl der produzierten Elemente, die Anzahl der insgesamt zu konsumierenden Elemente und die Anzahl der Elemente im Buffer.

**`get_next_time`, `get_random_amount`:**
```cpp
    [[nodiscard]] int get_next_time() const;
    [[nodiscard]] int get_random_amount() const;
```
Getter für die Zeit bis zum nächsten Produzenten/Konsumenten und die Anzahl der produzierten/konsumierten Elemente.
Wird von den ZUfallsgeneratoren verwendet.

**`produce`, `consume`:**
```cpp
    void produce(int amount);
    void consume(int amount);
```
Methoden, um Elemente zu produzieren oder zu konsumieren. Sie erhöhen bzw. verringern die Anzahl der Elemente im Buffer.

#### **`class ProducerEvent`**
ICh habe es so implementiert, dass sich ProducerEvent immer neu selbst einplant in einem zufälligen Zeitabstand.
**`Constructor`:**
```cpp
    ConsumerEvent(int t, Simulator& simulator, Entity& ent);
```
- `t`: Zeitpunkt, zu dem das Event ausgeführt werden soll
- `simulator`: Referenz auf den Simulator
- `ent`: Referenz auf die Entity, die die Produktion durchführt

**Destruktor:** default

**`execute`:**
```cpp
void ProducerEvent::execute() {
    if (!entity.is_full()) {
        entity.produce(entity.get_random_amount());
    }
    sim.add_event(std::make_unique<ProducerEvent>(entity.get_next_time(), sim, entity));
}
```
Führt die Produktion in der Entity durch und plant das nächste Produzenten-Event.

#### **`class ConsumerEvent`**
Auch ConsumerEvent plant sich immer neu selbst ein, bis die maximale Anzahl an Elementen konsumiert wurde.

**`Constructor`:**
```cpp
    ConsumerEvent(int t, Simulator& simulator, Entity& ent);
```
- `t`: Zeitpunkt, zu dem das Event ausgeführt werden soll
- `simulator`: Referenz auf den Simulator
- `ent`: Referenz auf die Entity, die die Produktion durchführt

**Destruktor:** default

**`execute`:**
```cpp
void ConsumerEvent::execute() {
    if (!entity.is_empty()) {
        entity.consume(entity.get_random_amount());
    }

    if (entity.get_products_consumed() < entity.get_max_consumed()) {
        sim.add_event(std::make_unique<ConsumerEvent>(entity.get_next_time(), sim, entity));
    } else {
        sim.stop();
    }
}
```
Führt die Konsumtion in der Entity durch und plant das nächste Konsumenten-Event. Wenn die maximale Anzahl an Elementen konsumiert wurde, wird die Simulation gestoppt.

Da diese zwei Events nur für Entity gelten/erstellt wurden, habe ich sie im selben File deklariert und definiert.
Man könnte es auch als eigene Klassefiles machen, jedoch müsste man dann kennzeiochnen, dass sie nur für Entity gelten.

#### **`class SingleEvent`**

**`Constructor`:**
```cpp
    SingleEvent(int t, Simulator& sim) : Event(t, sim) {}
```
- `t`: Zeitpunkt, zu dem das Event ausgeführt werden soll
- `sim`: Referenz auf den Simulator

**`execute`:**
```cpp
    void execute() override {
        std::cout << "Time " << sim.get_current_time() << ": SingleEvent executed.\n";
    }
```
Gibt eine Debug-Ausgabe aus, dass das Event ausgeführt wurde.

#### **`class SchedulingEvent`**

**`Constructor`:**
```cpp
    SchedulingEvent(int t, Simulator& sim) : Event(t, sim) {}
```
- `t`: Zeitpunkt, zu dem das Event ausgeführt werden soll
- `sim`: Referenz auf den Simulator

```cpp
    void execute() override {
        std::cout << "Time " << sim.get_current_time() << ": SchedulingEvent executed. " << "\n";
        eventsScheduled++;

        if (eventsScheduled < 5) {
            std::cout << "...SchedulingEvent schedules a new SchedulingEvent.\n";
            sim.add_event(std::make_unique<SchedulingEvent>(sim.get_current_time() + 5, sim));
        }
    }
```
Gibt eine Debug-Ausgabe aus, dass das Event ausgeführt wurde und ruft die Methode `scheduleNextEvent` auf.
Kann man so implementioeren, wenn man weiß, welches Event als nächstes ausgeführt werden soll.

#### **`class VariableEvent`**
Speichert einen unique_ptr auf das nächste Event, das ausgeführt werden soll. Es kann beliebige Arten von Events entgegennehmen.

**`Constructor`:**
```cpp
    VariableEvent(int t, Simulator& sim) : Event(t, sim) {}
```
- `t`: Zeitpunkt, zu dem das Event ausgeführt werden soll
- `sim`: Referenz auf den Simulator

```cpp
    void scheduleNextEvent() {
        if (nextEvent) {
            sim.add_event(std::move(nextEvent));
        }
    }
```
Methode, um das nächste Event zu einplanen.

**`execute`:**
```cpp
    void execute() override {
        std::cout << "Time " << sim.get_current_time() << ": VariableEvent executed.\n";
        scheduleNextEvent();
    }
```
Gibt eine Debug-Ausgabe aus, dass das Event ausgeführt wurde und ruft die Methode `scheduleNextEvent` auf, welche das nächste Event einplant.

### Testfälle
Als Tests dienen die Debug-Ausgaben, die die Reihenfolge der Events und die Anzahl der Events ausgeben.
Dabei ist auch der Zeitpunkt ersichtlich. Ich habe die Ausgaben in der Konsole mit den erwarteten Ergebnissen verglichen.

ZUerst werden die Testevents erstellt und in den Simulator eingefügt. Dann wird die Simulation gestartet. Die Ausgaben werden in der Konsole ausgegeben:
```cpp
void test_events() {
    std::cout << "Running Event Tests...\n";

    Simulator test;

    std::cout << "Testing SingleEvent...\n";
    test.add_event(std::make_unique<SingleEvent>(test.get_current_time() + 1, test));

    std::cout << "Testing VariableEvent...\n";
    test.add_event(std::make_unique<VariableEvent>(
        test.get_current_time() + 2, test,
        std::make_unique<SingleEvent>(test.get_current_time() + 3, test)
    ));

    std::cout << "Testing SchedulingEvent...\n";
    test.add_event(std::make_unique<SchedulingEvent>(test.get_current_time() + 5, test));

    test.run();
    std::cout << "**************Test completed*************\n";
}
```

**Ausgabe:**
```zsh
Running Event Tests...
Testing SingleEvent...
Testing VariableEvent...
Testing SchedulingEvent...
Time 1: SingleEvent executed.
Time 2: VariableEvent executed.
Time 3: SingleEvent executed.
Time 5: SchedulingEvent executed. 
...SchedulingEvent schedules a new SchedulingEvent.
Time 10: SchedulingEvent executed. 
...SchedulingEvent schedules a new SchedulingEvent.
Time 15: SchedulingEvent executed. 
...SchedulingEvent schedules a new SchedulingEvent.
Time 20: SchedulingEvent executed. 
...SchedulingEvent schedules a new SchedulingEvent.
Time 25: SchedulingEvent executed. 
Queue empty
Simulation stopped
**************Test completed*************
```

Dann wird die Entity getestet:
 Simulator sim;
    Entity e(sim, 100, 20);

    sim.add_event(std::make_unique<ConsumerEvent>(sim.get_current_time() + 1, sim, e));
    sim.add_event(std::make_unique<ProducerEvent>(sim.get_current_time() + 1, sim, e));

    std::string input;
    std::cout << "\n\nSimulation started. Press S for step mode, R for run mode.\n";
    std::getline(std::cin, input);

    if (input == "s" || input == "S") {
        while (!sim.is_stopped()) {
            std::cout << "Press enter for next step, R for run or S to stop ...\n";
            std::getline(std::cin, input);
            if (input == "r" || input == "R") {
                sim.run();
            } else if (input == "s" || input == "S") {
                sim.stop();
            } else {
                sim.step();
            }
        }
    } else if (input == "r" || input == "R") {
        sim.run();
    }

    std::cout << "*** Simulation beendet nach " << sim.get_current_time() << " Zeiteinheiten ***\n";

Dazu wird ein ConsumerEvent und ein ProducerEvent erstellt und in den Simulator eingefügt. 
```cpp
    sim.add_event(std::make_unique<ConsumerEvent>(sim.get_current_time() + 1, sim, e));
    sim.add_event(std::make_unique<ProducerEvent>(sim.get_current_time() + 1, sim, e));
```

Dann wird die Simulation gestartet. Der Benutzer kann entscheiden, ob die Simulation schrittweise oder automatisch ablaufen soll.
```cpp
if (input == "s" || input == "S") {
        while (!sim.is_stopped()) {
            std::cout << "Press enter for next step, R for run or S to stop ...\n";
            std::getline(std::cin, input);
            if (input == "r" || input == "R") {
                sim.run();
            } else if (input == "s" || input == "S") {
                sim.stop();
            } else {
                sim.step();
            }
        }
    } else if (input == "r" || input == "R") {
        sim.run();
    }
```

 Die Ausgaben werden in der Konsole ausgegeben:
```zsh
Simulation started. Press S for step mode, R for run mode.
R
Time 1: Produced 3, buffer = 3/10
Time 255: Produced 1, buffer = 4/10
Time 273: Produced 3, buffer = 7/10
Time 380: Consumed 2, buffer = 5/10 ConsumedItems: 2/20
Time 540: Consumed 3, buffer = 2/10 ConsumedItems: 5/20
Time 649: Produced 1, buffer = 3/10
Time 730: Produced 2, buffer = 5/10
Time 793: Produced 1, buffer = 6/10
Time 867: Consumed 1, buffer = 5/10 ConsumedItems: 6/20
Time 1210: Consumed 3, buffer = 2/10 ConsumedItems: 9/20
Time 1258: Produced 3, buffer = 5/10
Time 1263: Produced 2, buffer = 7/10
Time 1523: Produced 1, buffer = 8/10
Time 1691: Produced 1, buffer = 9/10
Time 1697: Consumed 1, buffer = 8/10 ConsumedItems: 10/20
Time 1899: Consumed 3, buffer = 5/10 ConsumedItems: 13/20
Time 1942: Produced 1, buffer = 6/10
Time 2074: Produced 3, buffer = 9/10
Time 2197: Produced 1, buffer = 10/10
Time 2236: Consumed 3, buffer = 7/10 ConsumedItems: 16/20
Time 2453: Produced 1, buffer = 8/10
Time 2521: Consumed 1, buffer = 7/10 ConsumedItems: 17/20
Time 2702: Consumed 3, buffer = 4/10 ConsumedItems: 20/20
Simulation stopped
*** Simulation beendet nach 2702 Zeiteinheiten ***
```
Fazit: funktioniert wunderbar, die Simulation läuft und die Events werden in der richtigen Reihenfolge ausgeführt.
Man könnte noch die Variablität der Zeit zwischen den Produzenten/Konsumenten erhöhen, sowie die Varianz der Anzahl der produzierten Produkte erhöhen um die Simulation realistischer zu machen. (je nach Problemstellung)