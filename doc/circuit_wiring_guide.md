# MediCool – Complete Circuit Schematic & Physical Wiring Guide

**Document Version:** 3.0 (Solid-State P-MOSFET & Dual-ADC Telemetry Design)  
**Project:** MediCool (Portable Medicine Cooling System)  
**Tinkerers' Lab / Vishwakarma Awards**  
**Updated:** 25 November 2026

---

## 1. Complete Bill of Materials (BOM) & Component Requirements

### 1.1 Master Component List
| Sl No | Component | Specification / Rating | Quantity | Role in Circuit | Status / Action |
| :---: | :--- | :--- | :---: | :--- | :--- |
| 1 | **ESP32 DevKit** | 38-pin or 30-pin, Dual Core | 1 | Master controller (PWM, sensors, OLED, BLE) | Already available |
| 2 | **Lithium Battery Pack** | 3S 11.1V (12.6V max), 10 Ah | 1 | Portable backup power source | Selected |
| 3 | **Peltier Module** | TEC1-12706 (12V, 6A, ~72W) | 1 | Thermoelectric cooling engine | Selected |
| 4 | **Cold Blower Fan** | 5010 Turbo Blower (12V, double ball) | 1 | Internal chamber air circulation | Selected |
| 5 | **Hot Blower Fan** | 7530 High-CFM Blower (12V) | 1 | External heatsink forced heat exhaust | Selected |
| 6 | **Large Heatsink** | 90 × 90 mm finned aluminum | 1 | Hot-side heat dissipation | Selected |
| 7 | **Small Heatsink** | 40 × 40 mm finned aluminum | 1 | Cold-side heat absorption | Selected |
| 8 | **Low-Side N-MOSFETs** | **IRLZ44N** (Logic-Level N-Channel) | 3 | Low-side PWM switches (Peltier, Hot Fan, Cold Fan) | Selected |
| 9 | **High-Side P-MOSFET** | **IRF4905** (Power P-Channel, -55V, -74A) | 1 | Solid-state automatic battery changeover switch | **Replaces Relay** |
| 10 | **OLED Display** | 0.96 inch I2C (SSD1306, 128×64) | 1 | Temperature, battery & status UI | Already available |
| 11 | **Push Buttons** | 6×6×5 mm tactile switches (NO) | 3 | Temp setpoint & UI mode controls (uses internal pull-up) | Pack of 10 |
| 12 | **Thermal Paste** | High-conductivity compound (Noel) | 1 | Heatsink/Peltier interface thermal grease | Selected |
| 13 | **Logic Buck Converter** | 12V $\to$ 5V (LM2596 / mini buck) | 1 | Regulated 5V supply for ESP32 & OLED | Selected |
| 14 | **Main Power Buck Converter** | **300W 20A DC-DC Step-Down Buck** | 1 | Steps 20V PD down to clean, regulated ~12.5V | **Selected** |
| 15 | **3S Battery Charger Module** | **XL4015 Red 5A CC/CV Step-Down** | 1 | Charges 3S battery at 12.60V / 2.5A | Selected |
| 16 | **Fuse & Inline Holder** | 10A Blade / Glass DC Fuse | 1 | Battery branch overcurrent protection | Selected |
| 17 | **Master Power Switch** | Rocker / Toggle switch (10A rated) | 1 | Main circuit ON/OFF breaker | Selected |
| 18 | **Berg Strip Headers** | 40×1 Female single-row header | 2 | Sockets for ESP32 and daughterboards | Selected |
| 19 | **USB-C PD Decoy Trigger** | 100W PD/QC Trigger Board | 1 | Negotiates 20V DC from 90W USB-C charger | Selected |

---

### 1.2 Master Resistor Inventory (All 12 Resistors)
All resistors are standard **$1/4\text{ W}$ ($0.25\text{ W}$) through-hole resistors**. Use **1% Metal Film** for the four voltage-divider resistors for accurate battery and charger readings.

| Resistor | Value | Rating / Type | Exact Connection Points | Purpose |
| :---: | :---: | :---: | :--- | :--- |
| **$R_{\text{bat1}}$** | **$100\text{ k}\Omega$** | $1/4\text{ W}$, 1% Metal Film | Between **Battery (+) [after 10A fuse]** and **ESP32 GPIO 35** | Top half of Battery Voltage Divider |
| **$R_{\text{bat2}}$** | **$22\text{ k}\Omega$** | $1/4\text{ W}$, 1% Metal Film | Between **ESP32 GPIO 35** and **GND** | Bottom half of Battery Voltage Divider |
| **$R_{\text{vin1}}$** | **$100\text{ k}\Omega$** | $1/4\text{ W}$, 1% Metal Film | Between **20V PD Trigger (+)** and **ESP32 GPIO 34** | Top half of Charger Detect Divider |
| **$R_{\text{vin2}}$** | **$15\text{ k}\Omega$** | $1/4\text{ W}$, 1% Metal Film | Between **ESP32 GPIO 34** and **GND** | Bottom half of Charger Detect Divider |
| **$R_{\text{pmos}}$** | **$10\text{ k}\Omega$** | $1/4\text{ W}$, 5% or 1% | Between **IRF4905 P-MOSFET Gate (Pin 1)** and **GND** | Pull-down: snaps battery ON instantly when unplugged |
| **$R_{\text{pullup}}$** | **$4.7\text{ k}\Omega$** | $1/4\text{ W}$, 5% or 1% | Between **ESP32 3.3V** and **GPIO 4 (Data)** | 1-Wire bus pull-up for the 3 DS18B20 sensors |
| **$R_{\text{g1}}$** | **$150\ \Omega$** | $1/4\text{ W}$, 5% or 1% | Between **ESP32 GPIO 25** and **$Q_1$ (Peltier) Gate** | Limits gate inrush current |
| **$R_{\text{g2}}$** | **$150\ \Omega$** | $1/4\text{ W}$, 5% or 1% | Between **ESP32 GPIO 26** and **$Q_2$ (Hot Fan) Gate** | Limits gate inrush current |
| **$R_{\text{g3}}$** | **$150\ \Omega$** | $1/4\text{ W}$, 5% or 1% | Between **ESP32 GPIO 27** and **$Q_3$ (Cold Fan) Gate** | Limits gate inrush current |
| **$R_{\text{pd1}}$** | **$10\text{ k}\Omega$** | $1/4\text{ W}$, 5% or 1% | Between **$Q_1$ Gate** and **GND** | Pull-down: keeps Peltier firmly OFF at boot |
| **$R_{\text{pd2}}$** | **$10\text{ k}\Omega$** | $1/4\text{ W}$, 5% or 1% | Between **$Q_2$ Gate** and **GND** | Pull-down: keeps Hot Fan firmly OFF at boot |
| **$R_{\text{pd3}}$** | **$10\text{ k}\Omega$** | $1/4\text{ W}$, 5% or 1% | Between **$Q_3$ Gate** and **GND** | Pull-down: keeps Cold Fan firmly OFF at boot |

> **Resistor Shopping List (12 pcs total):**  
> • $100\text{ k}\Omega \times 2$ (1% metal film)  
> • $22\text{ k}\Omega \times 1$ (1% metal film)  
> • $15\text{ k}\Omega \times 1$ (1% metal film)  
> • $10\text{ k}\Omega \times 4$  
> • $4.7\text{ k}\Omega \times 1$  
> • $150\ \Omega \times 3$  

---

### 1.3 Master Diode, Inductor & Capacitor Inventory
Because the mechanical relay has been replaced by the **IRF4905 P-MOSFET**, the old `1N4007` relay coil diode is **no longer needed**. Instead, we use **3× `SBD1045LCT`** (or `MBR1045`) and **2× `1N5819`**:

| Component | Specification | Quantity | Purpose |
| :--- | :--- | :---: | :--- |
| **DS18B20 Digital Probes** | Waterproof stainless-steel probe, 1m cable | **3** | Top chamber, Bottom chamber, and Hot heatsink. |
| **Toroidal Power Inductor ($L_1$)** | $47\ \mu\text{H}$ to $100\ \mu\text{H}$, $\ge 10\text{ A}$ | **1** | LC filter inductor for smooth Peltier DC drive. |
| **Heavy Schottky Diodes** | **SBD1045LCT** or **MBR1045** ($10\text{ A}, 45\text{ V}$) | **3** | **1.** Peltier LC filter freewheeling ($D_{tec}$)<br>**2.** XL4015 anti-backfeed ($D_{chg}$)<br>**3.** P-MOSFET power-path isolation ($D_1$) |
| **Small Flyback Diodes** | **1N5819** ($1\text{ A}, 40\text{ V}$ Schottky) | **2** *(+1 spare)* | Inductive spike clamping across Hot Fan & Cold Fan. |
| **LC Filter Capacitor ($C_1$)** | $470\ \mu\text{F}$ to $1000\ \mu\text{F} / 25\text{ V}$ Low-ESR Electrolytic | **1** | Ripple smoothing directly across Peltier terminals. |
| **Main Bus Buffer Capacitor ($C_{buf}$)** | $1000\ \mu\text{F}$ to $2200\ \mu\text{F} / 25\text{ V}$ Electrolytic | **1** | Bridges solid-state switchover & absorbs PWM surges. |
| **TO-220 Heatsink Clips** | Small aluminum clip-on heatsinks | **2** | 1 for $Q_1$ (Peltier IRLZ44N), 1 for IRF4905 P-MOSFET. |

---

## 2. Complete Architecture Block Diagram

![MediCool System Architecture Block Diagram](system_architecture_block_diagram.png)

### 2.1 Master System Flow (v3.0 Solid-State P-MOSFET Map)
```text
[USB-C PD Adapter (90W)]
         │
         ▼
[PD Decoy Trigger (20V DC)] ──┬──► [Divider 2: 100kΩ / 15kΩ] ──► ESP32 GPIO 34 (Charger Sense)
                              │
                              ├──► [XL4015 CC/CV Charger] (12.60V @ 2.5A)
                              │         │
                              │         ▼
                              │    [Schottky D_chg (SBD1045LCT)] (Anti-backfeed)
                              │         │
                              │         ▼
                              │    [3S 10Ah Battery Pack] ──► [10A Fuse] ──┬──► [Divider 1: 100kΩ / 22kΩ] ──► ESP32 GPIO 35
                              │                                            │
                              │                                            ▼
                              │                                [IRF4905 P-MOSFET]
                              │                                 (Drain ◄──► Source)
                              │                                      ▲ (Gate)
[300W Step-Down Buck] ◄───────┘                                      │
(Adjusted to ~12.5V–12.8V)                                           │
         │                                                           │
         ├──► Node X ────────────────────────────────────────────────┴──► [10kΩ Pull-Down] ──► GND
         │
         ▼
   [Schottky D1 (SBD1045LCT)] (Drops ~0.4V -> ~12.1V–12.4V)
         │
         ├───────────────────────────────────────────────────────────┘ (Source joins Main Bus)
         ▼
[+12V MAIN SYSTEM BUS] (Buffered with 2200µF / 25V Cap to GND)
         │
         ├───────────────────┬───────────────────────────┬────────────────────┐
         ▼                   ▼                           ▼                    ▼
[12V->5V Buck]       [Peltier TEC1-12706]        [7530 Hot Blower]    [5010 Cold Blower]
         │                   │ (via LC filter:           │ (1N5819 flyback)   │ (1N5819 flyback)
         ▼ (5V)              ▼  L1 + D_tec + C1)         ▼                    ▼
     [ESP32]            [IRLZ44N Q1]                [IRLZ44N Q2]         [IRLZ44N Q3]
  • OLED (21/22)             │                           │                    │
  • Buttons (18/19/23)       └───────────────┬───────────┴────────────────────┘
  • 3x DS18B20 (GPIO 4)                      ▼
  • ADC Sense (GPIO 34/35)          [Common Ground (GND)]
```

### 2.2 Interactive Power & Control Flowchart (v3.0 Solid-State)
```mermaid
flowchart TD
    USBC["USB-C 90W Adapter (20V/4.5A)"] --> TRIGGER["PD Decoy Trigger (20V DC)"]
    
    subgraph External_Power_20V ["20V DC Primary Rail"]
        TRIGGER -->|"20V DC"| BUCK_MAIN["300W Step-Down Buck<br>(20V to ~12.5V)"]
        TRIGGER -->|"20V DC"| CHARGER["XL4015 CC/CV Charger<br>(20V to 12.6V @ 2.5A)"]
        TRIGGER -->|"100k / 15k Divider"| SENSE_VIN["ESP32 GPIO 34 (20V Sense)"]
    end

    CHARGER -->|"12.6V via D_chg (SBD1045LCT)"| BAT["3S 10Ah Battery Pack"]
    BAT -->|"11.1V Nominal"| FUSE["10A Fuse"]
    FUSE -->|"100k / 22k Divider"| SENSE_VBAT["ESP32 GPIO 35 (Bat Sense)"]
    
    BUCK_MAIN -->|"~12.5V (Node X)"| D1["Schottky Diode D1 (SBD1045LCT)"]
    BUCK_MAIN -->|"Holds Gate High (+12.5V)"| PMOS_GATE["IRF4905 Gate + 10k Pull-Down"]
    FUSE -->|"Drain"| PMOS["IRF4905 P-MOSFET"]
    PMOS_GATE --> PMOS
    
    D1 -->|"~12.1V"| BUS_12V["+12V Main System Bus<br>(Buffered by 2200uF Cap)"]
    PMOS -->|"Source (~11.1-12.6V on Bat)"| BUS_12V
    
    subgraph System_12V_Bus ["12V Main System Bus"]
        BUS_12V --> BUCK_5V["12V to 5V Buck"]
        BUS_12V --> PELTIER_LOOP["Peltier + LC Filter (L1, D_tec, C1)"]
        BUS_12V --> FAN_HOT["7530 Hot Blower Fan + 1N5819"]
        BUS_12V --> FAN_COLD["5010 Cold Blower Fan + 1N5819"]
    end

    BUCK_5V -->|"5V DC"| ESP32["ESP32 Microcontroller"]
    
    ESP32 -->|"GPIO 25 (PWM via 150Ω)"| Q1["IRLZ44N #1 (Peltier)"]
    ESP32 -->|"GPIO 26 (PWM via 150Ω)"| Q2["IRLZ44N #2 (Hot Fan)"]
    ESP32 -->|"GPIO 27 (PWM via 150Ω)"| Q3["IRLZ44N #3 (Cold Fan)"]
    ESP32 -->|"GPIO 21/22 (I2C)"| OLED["0.96 inch I2C OLED"]
    ESP32 -->|"GPIO 4 (1-Wire + 4.7kΩ)"| SENSOR["3x DS18B20 Temp Probes"]
    ESP32 -->|"GPIO 18/19/23"| BUTTONS["3x Push Buttons"]
```

---

## 3. Physical Pin-by-Pin Wiring & Subsystem Details

### 3.1 Component Pin Orientations
* **MOSFETs (`IRLZ44N` N-Channel & `IRF4905` P-Channel, TO-220 Package)**:
  * Hold the MOSFET facing you (metal tab on back, plastic face with writing towards you, legs pointing downward):
    * **Pin 1 (Left Leg)** = **GATE (G)**
    * **Pin 2 (Center Leg)** = **DRAIN (D)** (electrically connected to the metal heatsink tab)
    * **Pin 3 (Right Leg)** = **SOURCE (S)**
* **Diodes (`SBD1045LCT`, `1N5819`)**:
  * For axial `1N5819`: The end marked with a **silver/white band** is the **CATHODE (–)**; the unmarked end is the **ANODE (+)**.
  * For `SBD1045LCT` (TO-220 3-pin dual-diode package): **Pin 1 & Pin 3 (Outer Legs)** = **ANODES (+)**; **Pin 2 (Center Leg & Metal Tab)** = **COMMON CATHODE (–)**. *(You can tie Pin 1 and Pin 3 together for full 10A current sharing!)*
* **Electrolytic Capacitors**:
  * **Longer leg** = **Positive (+)**
  * **Shorter leg** with the colored stripe marked `–` = **Negative (–)**
* **Toroidal Inductor**:
  * Two heavy copper wire leads (Terminal A and Terminal B). **No polarity** (bidirectional).

---

### 3.2 Solid-State Automatic Switchover (`IRF4905` P-MOSFET + Diode `D1`)
This circuit replaces the mechanical relay with zero moving parts and zero switchover blackout.

```text
300W Buck OUT+ (~12.5V–12.8V)
         │
         ├───► Node X ──────────────────► [SBD1045LCT Diode D1] ───┬───► [+12V MAIN SYSTEM BUS]
         │                                (Anode -> Cathode)       │
         │                                                         │
         └───► IRF4905 Pin 1 (GATE)       IRF4905 Pin 3 (SOURCE) ──┘
                     │                    IRF4905 Pin 2 (DRAIN)  ◄─────── [Battery (+) via 10A Fuse]
                     │
                  [10kΩ R_pmos]
                     │
                    GND
```

#### How It Works Automatically:
1. **When USB-C 20V is Plugged In:**
   * The 300W Buck feeds **~12.5V–12.8V** to Node X.
   * After passing through Schottky Diode $D_1$ (~0.4V drop), the Main System Bus sits at **~12.1V–12.4V**.
   * The P-MOSFET **Gate** sees **+12.5V** while its **Source** sees **+12.1V**. Since $V_{GS} = V_G - V_S \approx +0.4\text{V}$ (positive, not negative), the P-MOSFET stays **completely OFF**, isolating the battery so it can charge peacefully via the XL4015!
2. **When USB-C 20V is Unplugged:**
   * The 300W Buck output drops to $0\text{ V}$.
   * Resistor **$R_{\text{pmos}}$ ($10\text{ k}\Omega$)** immediately pulls the P-MOSFET **Gate** to **$0\text{ V}$ (GND)**.
   * Meanwhile, the P-MOSFET's internal body diode briefly conducts battery voltage ($\approx 11.5\text{V}$) to the **Source**, making $V_{GS} = 0\text{V} - 11.5\text{V} = -11.5\text{V}$.
   * The IRF4905 snaps **100% ON** in microseconds ($R_{DS(on)} = 0.02\ \Omega$, virtually zero heat/voltage drop!), powering the entire cooler from the battery.
   * Diode $D_1$ blocks battery power from leaking backward into the unpowered 300W Buck.
   * The **$2200\ \mu\text{F} / 25\text{ V}$ Buffer Capacitor** across the `+12V Main Bus` ensures the ESP32 never experiences even a microsecond of voltage dip.

> [!NOTE]
> Notice that the **Battery (+)** goes to **Pin 2 (DRAIN)** and the **+12V Bus** goes to **Pin 3 (SOURCE)**. This orientation is deliberate: it ensures the P-MOSFET's internal body diode points *from* Battery *toward* the Load, so external 12.5V can never backfeed into the battery through the body diode.

---

### 3.3 Dual Voltage Dividers (ESP32 Battery & Charger Telemetry)
ESP32 ADC pins (`GPIO 34` and `GPIO 35`) can only tolerate a maximum of **3.3 V**. These two dividers safely scale down our 12.6V battery and 20V USB-PD rails into the safe $0\text{–}3.3\text{ V}$ range.

#### Divider 1: Battery Level Sense (`GPIO 35`)
```text
Battery (+) [After 10A Fuse]
         │
     [100 kΩ]  (R_bat1)
         │
         ├──────────► ESP32 GPIO 35 (Reads ~2.27V at 12.6V)
         │
     [22 kΩ]   (R_bat2)
         │
        GND
```
* **Formula**: $V_{\text{GPIO35}} = V_{\text{bat}} \times \frac{22}{100 + 22} = V_{\text{bat}} \times 0.1803$  
  At $12.6\text{ V}$ full charge, `GPIO 35` sees **$2.27\text{ V}$** (well within the $3.3\text{ V}$ limit).

#### Divider 2: 20V USB-C PD Sense (`GPIO 34`)
```text
USB-C PD Trigger (+) [20V Line]
         │
     [100 kΩ]  (R_vin1)
         │
         ├──────────► ESP32 GPIO 34 (Reads ~2.61V at 20.0V)
         │
     [15 kΩ]   (R_vin2)
         │
        GND
```
* **Formula**: $V_{\text{GPIO34}} = V_{\text{PD}} \times \frac{15}{100 + 15} = V_{\text{PD}} \times 0.1304$  
  At $20.0\text{ V}$ PD input, `GPIO 34` sees **$2.61\text{ V}$**. This lets the firmware detect `USB-PD Connected` vs `Battery Mode` immediately.

---

### 3.4 The Peltier LC Filter Circuit (`GPIO 25` & `Q1`)

![Peltier LC Filter and Blower Fan Driver Schematics](peltier_and_fan_circuits.png)

```text
               +12V Main Bus
                 │
                 ├───► [Peltier RED Wire (+)] ─────────┐
                 │                                     │
                 ├───► [C1 470µF (+) Longer Leg]       │
                 │                                 [PELTIER MODULE]
                 ├───► [D_tec CATHODE (Center Pin)]    │
                 │                                     │
                 │     [Peltier BLACK Wire (-)] ◄──────┘
                 │       │
                 │       ├───► [C1 470µF (-) Shorter Leg]
                 │       │
                 │       └───► [L1 Inductor Terminal A]
                 │
                 │             [L1 Inductor Terminal B]
                 │               │
                 └───────────────┼─────────┐
                                 │         │
                                 │    [D_tec ANODE (Outer Pins)]
                                 │         │
                                 ▼         ▼
                              Q1 Pin 2 (DRAIN)
                             ┌───────────────────┐
ESP32 GPIO 25 ──► [150Ω] ───►│ Pin 1 (GATE)      │
                             │                   │
                 ┌──────────►│ Pin 3 (SOURCE)    │
                 │           └───────────────────┘
                 │                     │
              [10kΩ]                   ▼
                 │                   [GND]
                 ▼
               [GND]
```

#### Step-by-Step Soldering (Peltier LC Filter):
1. Solder the **Peltier RED wire (+)**, the **$470\ \mu\text{F}$ Capacitor (+) Longer Leg**, and **`D_tec` (`SBD1045LCT`) CATHODE (Center Leg)** directly to the **+12V Main Bus**.
2. Solder the **Peltier BLACK wire (–)**, the **$470\ \mu\text{F}$ Capacitor (–) Shorter Leg**, and **Inductor $L_1$ Terminal A** together at one isolated junction node.
3. Solder **Inductor $L_1$ Terminal B** and **`D_tec` ANODE (Outer Leg(s))** directly to **$Q_1$ (`IRLZ44N`) Pin 2 (DRAIN)**.
4. Solder **$Q_1$ Pin 3 (SOURCE)** directly to **Common GND**.
5. Solder **$R_{\text{pd1}}$ ($10\text{ k}\Omega$)** across **$Q_1$ Pin 1 (GATE)** and **Pin 3 (SOURCE / GND)**.
6. Connect **$R_{\text{g1}}$ ($150\ \Omega$)** between **ESP32 GPIO 25** and **$Q_1$ Pin 1 (GATE)**.

---

### 3.5 The Blower Fan Low-Side Driver Circuits (`GPIO 26` & `GPIO 27`)
Both the **7530 Hot Blower Fan** and the **5010 Cold Blower Fan** use identical low-side MOSFET drivers:

```text
               +12V Main Bus
                 │
                 ├───► [Fan RED Wire (+)] ────────────┐
                 │                                    │
                 └───► [1N5819 CATHODE (Stripe)]      │
                                                   [12V BLOWER FAN]
                       [1N5819 ANODE (No Stripe)]     │
                         │                            │
                         │     [Fan BLACK Wire (-)] ◄─┘
                         │       │
                         ▼       ▼
                       MOSFET Pin 2 (DRAIN)
                      ┌───────────────────┐
ESP32 GPIO ──► [150Ω]►│ Pin 1 (GATE)      │
 (26 or 27)           │                   │
          ┌──────────►│ Pin 3 (SOURCE)    │
          │           └───────────────────┘
          │                     │
       [10kΩ]                   ▼
          │                   [GND]
          ▼
        [GND]
```
* **Hot Fan (7530)**: Controlled by **ESP32 GPIO 26** via **$150\ \Omega$ ($R_{\text{g2}}$)** + **$10\text{ k}\Omega$ ($R_{\text{pd2}}$)**.
* **Cold Fan (5010)**: Controlled by **ESP32 GPIO 27** via **$150\ \Omega$ ($R_{\text{g3}}$)** + **$10\text{ k}\Omega$ ($R_{\text{pd3}}$)**.

---

## 4. The 3-Sensor 1-Wire Digital Network

All 3 DS18B20 digital probes share the exact same 3 wires in parallel on **ESP32 GPIO 4**:

```text
   ESP32 3.3V ────────────────┬───────────────┬───────────────┬────────────────┐
                              │               │               │                │
                           [4.7kΩ]         Red (VCC)       Red (VCC)        Red (VCC)
                              │               │               │                │
   ESP32 GPIO 4 ──────────────┴─────────── Yellow (DATA)── Yellow (DATA)── Yellow (DATA)
                                              │               │                │
                                          [Sensor 1]      [Sensor 2]       [Sensor 3]
                                         (Chamber Top)  (Chamber Bottom) (Hot Heatsink)
                                              │               │                │
   Common GND ──────────────────────────── Black (GND)──── Black (GND)──── Black (GND)
```

---

## 5. Master Point-to-Point Wiring Checklist

| Source Pin / Wire | Target Pin / Wire | Gauge | Function / Notes |
| :--- | :--- | :---: | :--- |
| **PD Decoy (+) Output (20V)** | **300W Buck Module `IN+`** | 18 AWG | Main 20V DC supply line. |
| **PD Decoy (+) Output (20V)** | **XL4015 Charger `IN+`** | 20 AWG | 20V DC charging feed line. |
| **PD Decoy (+) Output (20V)** | **$R_{\text{vin1}}$ ($100\text{ k}\Omega$) $\to$ GPIO 34** | 24 AWG | Charger detect divider (`R_vin2` $15\text{ k}\Omega$ to GND). |
| **PD Decoy (–) Output** | **Common Ground (GND)** | 18 AWG | Power ground return. |
| **XL4015 Charger `OUT+`** | **$D_{\text{chg}}$ (`SBD1045LCT`) Anode** | 20 AWG | Anti-backfeed charging output. |
| **$D_{\text{chg}}$ Cathode** | **Battery Positive (+) Terminal** | 18 AWG | 12.60V CC/CV charging current. |
| **XL4015 Charger `OUT-`** | **Common Ground (GND)** | 20 AWG | Charger ground return. |
| **Battery Positive (+)** | **10A Fuse Holder Input** | 18 AWG | Overcurrent protection. |
| **10A Fuse Holder Output** | **$R_{\text{bat1}}$ ($100\text{ k}\Omega$) $\to$ GPIO 35** | 24 AWG | Battery sense divider (`R_bat2` $22\text{ k}\Omega$ to GND). |
| **10A Fuse Holder Output** | **IRF4905 Pin 2 (DRAIN)** | 18 AWG | Battery input to solid-state switch. |
| **Battery Negative (–)** | **Common Ground (GND)** | 18 AWG | Battery ground return. |
| **300W Buck `OUT+` (~12.5V)** | **IRF4905 Pin 1 (GATE)** | 24 AWG | Holds P-MOSFET OFF when external power is active. |
| **IRF4905 Pin 1 (GATE)** | **$R_{\text{pmos}}$ ($10\text{ k}\Omega$) $\to$ GND** | Leads | Pulls gate to 0V when unplugged to turn battery ON. |
| **300W Buck `OUT+` (~12.5V)** | **$D_1$ (`SBD1045LCT`) Anode** | 18 AWG | Feeds external power into main bus. |
| **$D_1$ Cathode & IRF4905 Pin 3 (SOURCE)** | **+12V Main System Bus** | 16–18 AWG | Combined automatic power bus! |
| **+12V Main Bus to GND** | **$2200\ \mu\text{F} / 25\text{ V}$ Buffer Cap** | Leads | Bridges switchover & absorbs surges. |
| **+12V Main Bus** | **12V $\to$ 5V Buck `IN+`** | 22 AWG | Powers logic buck (`OUT+` 5V $\to$ ESP32 `VIN`). |
| **+12V Main Bus** | **Peltier Red (+), $C_1$ (+), $D_{\text{tec}}$ Cathode** | 18 AWG | Peltier LC Filter positive rail. |
| **Peltier Black (–)** | **$C_1$ (–) & Inductor $L_1$ Term A** | 18 AWG | LC Filter junction. |
| **$L_1$ Term B & $D_{\text{tec}}$ Anode** | **$Q_1$ (`IRLZ44N`) Pin 2 (DRAIN)** | 18 AWG | Filtered PWM switching node. |
| **ESP32 GPIO 25** | **$Q_1$ Gate via $150\ \Omega$ ($10\text{ k}\Omega$ to GND)** | 24 AWG | Peltier PWM control. |
| **+12V Main Bus** | **Hot Fan Red (+) & `1N5819` Cathode** | 22 AWG | Hot blower positive feed. |
| **Hot Fan Black (–) & `1N5819` Anode** | **$Q_2$ (`IRLZ44N`) Pin 2 (DRAIN)** | 22 AWG | Hot blower switching node. |
| **ESP32 GPIO 26** | **$Q_2$ Gate via $150\ \Omega$ ($10\text{ k}\Omega$ to GND)** | 24 AWG | Hot blower PWM control. |
| **+12V Main Bus** | **Cold Fan Red (+) & `1N5819` Cathode** | 22 AWG | Cold blower positive feed. |
| **Cold Fan Black (–) & `1N5819` Anode** | **$Q_3$ (`IRLZ44N`) Pin 2 (DRAIN)** | 22 AWG | Cold blower switching node. |
| **ESP32 GPIO 27** | **$Q_3$ Gate via $150\ \Omega$ ($10\text{ k}\Omega$ to GND)** | 24 AWG | Cold blower PWM control. |
| **$Q_1, Q_2, Q_3$ Pin 3 (SOURCE)** | **Common Ground (GND)** | 18 AWG | Low-side MOSFET return path. |
| **ESP32 3.3V, GPIO 4, GND** | **3× DS18B20 Probes ($4.7\text{ k}\Omega$ 3.3V–GPIO 4)** | 24 AWG | 1-Wire temperature bus. |
| **ESP32 3.3V, GND, 21, 22** | **OLED (`VCC`, `GND`, `SDA`, `SCL`)** | 24 AWG | I2C display. |
| **ESP32 GPIO 18, 19, 23** | **3× Push Buttons $\to$ GND** | 24 AWG | Up, Down, Mode/Lock buttons (internal pull-up). |

---

## 6. Bench Calibration & Commissioning Sequence

1. **Step 1: Calibrate the 300W Buck Converter**
   * Connect **only** the 20V PD trigger to the 300W Buck input (no loads connected).
   * Adjust the output voltage trimpot until your multimeter reads **$12.50\text{ V}$ to $12.80\text{ V}$** (after passing through Schottky Diode $D_1$, this delivers a clean **$\approx 12.1\text{ V–}12.4\text{ V}$** to the Main Bus and keeps the IRF4905 Gate higher than its Source).
2. **Step 2: Calibrate the XL4015 Charger Module**
   * Connect 20V to the XL4015 input (battery disconnected).
   * Adjust the **CV (Voltage)** trimpot until the voltage *after* anti-backfeed diode $D_{\text{chg}}$ reads **strictly $12.60\text{ V}$** (or **$\approx 13.00\text{ V}$** directly on `OUT+` before the diode).
   * Set your multimeter to $10\text{ A}$ DC mode, touch briefly across `OUT+` and `OUT-`, and adjust the **CC (Current)** trimpot to **$2.0\text{ A–}2.5\text{ A}$**.
3. **Step 3: Test P-MOSFET Switchover (Without Peltier)**
   * Wire the IRF4905, $D_1$, $R_{\text{pmos}}$, $2200\ \mu\text{F}$ cap, and 5V buck converter.
   * Plug in 20V USB-C + connect the 3S battery: verify the `+12V Main Bus` measures **$\approx 12.1\text{ V}$**.
   * Unplug the USB-C cable: verify the `+12V Main Bus` smoothly holds battery voltage ($\approx 11\text{–}12\text{ V}$) with **zero ESP32 reboot**.

---

## 7. Hardware Troubleshooting: "Why Does My Battery Read ~19V?"

> [!WARNING]
> **Check your multimeter first before connecting anything!**

1. **Cause 1 (Most Common): Low 9V Battery Inside Your Multimeter**
   * Cheap digital multimeters (like yellow DT830D meters) use an internal 9V battery as their voltage reference. When that 9V battery gets weak, the meter **over-reads wildly** — a real $12.0\text{ V}$ pack can display **$17\text{ V–}19\text{ V}$**!
   * **Quick 10-Second Test**: Measure a known USB 5V port or the ESP32 `3V3` pin. If 5V reads $7\text{–}8\text{ V}$, replace the multimeter's 9V battery immediately.
2. **Cause 2: What if the Battery Pack Really *IS* 19V (e.g., a 5S Pack)?**
   * If a verified, accurate multimeter confirms your battery sits at **18.5V–21V** (a 5S Li-ion pack instead of 3S 11.1V), **do NOT connect it directly to the P-MOSFET / 12V Main Bus**, or you will over-voltage the fans and Peltier.
   * Instead, you must use the **Common-Buck Topology**:
     * Place the **P-MOSFET + $D_1$ switchover BEFORE the 300W Step-Down Buck** (selecting between 20V PD and 19V Battery).
     * Feed the selected $\approx 19\text{–}20\text{ V}$ into the **300W Step-Down Buck** so the buck regulates **both** sources down to a clean **$12.0\text{ V}$** for the Main Bus!
     * *(Note: If your pack is genuinely 5S 21V, the XL4015 CV trimpot would also need to be set to $21.0\text{ V}$ instead of $12.6\text{ V}$, and `R_bat2` changed from $22\text{ k}\Omega$ to $15\text{ k}\Omega$).*


---

## 8. Step-by-Step Physical Assembly Walkthrough ("Wire This to That")

Follow these 8 stages in order when physically building the circuit on your bench. Every single wire has a clear start and end point.

### Stage 1: Common Ground & USB-C PD Trigger (20V Input)
1. **Create a Common Ground (`GND`) Rail**: Pick one thick terminal block or central solder busbar as your **Master `GND`**. Every negative (`–`) wire in the entire project connects here.
2. **PD Trigger Negative (`–`)**: Connect the `–` pad of the **100W USB-C PD Trigger** directly to **Master `GND`**.
3. **PD Trigger Positive (`+` 20V)**: Run a thick wire from the `+` pad of the **PD Trigger** and split it to **3 places**:
   * **Branch A** $\to$ **`IN+`** of the **300W Step-Down Buck Converter**.
   * **Branch B** $\to$ **`IN+`** of the **XL4015 Charger Module**.
   * **Branch C** $\to$ One leg of resistor **$R_{\text{vin1}}$ ($100\text{ k}\Omega$)** (for the 20V sense divider).

---

### Stage 2: XL4015 Battery Charger & 3S Battery Pack
1. Connect **XL4015 `IN–`** $\to$ **Master `GND`**.
2. Connect **XL4015 `OUT–`** $\to$ **Master `GND`**.
3. Connect **XL4015 `OUT+`** $\to$ **Anode (outer leg(s))** of Schottky Diode **$D_{\text{chg}}$ (`SBD1045LCT`)**.
4. Connect the **Cathode (center leg)** of **$D_{\text{chg}}$** $\to$ **Battery Positive (`+`)** terminal.
5. Connect the **Battery Negative (`–`)** terminal $\to$ **Master `GND`**.
6. Connect the **Battery Positive (`+`)** terminal $\to$ One side of the **10A Inline Fuse Holder**. *(Leave the fuse out until all wiring is double-checked!)*

---

### Stage 3: Solid-State Automatic Switchover (`IRF4905` P-MOSFET + Diode $D_1$)
1. Connect **300W Buck `IN–`** and **300W Buck `OUT–`** $\to$ **Master `GND`**.
2. From **300W Buck `OUT+`** (calibrated to **12.5V–12.8V**), split the wire to **2 places**:
   * **Wire 1** $\to$ **Anode (outer leg(s))** of Schottky Diode **$D_1$ (`SBD1045LCT`)**.
   * **Wire 2** $\to$ **Pin 1 (GATE, left leg)** of the **`IRF4905` P-MOSFET**.
3. Solder resistor **$R_{\text{pmos}}$ ($10\text{ k}\Omega$)** between **`IRF4905` Pin 1 (GATE)** and **Master `GND`**.
4. Connect the wire coming out of the **10A Fuse Holder** (from Battery `+`) $\to$ **`IRF4905` Pin 2 (DRAIN, center leg)**.
5. Join the **Cathode (center leg) of $D_1$** and **`IRF4905` Pin 3 (SOURCE, right leg)** together. **This combined junction is your `+12V Main System Bus`!**
6. Connect the **$2200\ \mu\text{F} / 25\text{ V}$ Buffer Capacitor** across the Main Bus:
   * **Longer leg (`+`)** $\to$ **`+12V Main System Bus`**.
   * **Shorter leg (`–` stripe)** $\to$ **Master `GND`**.

---

### Stage 4: ESP32 Power Supply (`12V -> 5V Buck`)
1. Connect **`+12V Main System Bus`** $\to$ **`IN+`** of the **12V $\to$ 5V Mini Buck Converter**.
2. Connect **12V $\to$ 5V Buck `IN–`** and **`OUT–`** $\to$ **Master `GND`**.
3. Connect **12V $\to$ 5V Buck `OUT+` (5.0V)** $\to$ **ESP32 `VIN` (or `5V`)** pin.
4. Connect **ESP32 `GND`** pin $\to$ **Master `GND`**.

---

### Stage 5: Dual Voltage Dividers (ESP32 Sensing)
1. **20V Charger Detect (`GPIO 34`)**:
   * Take the free leg of **$R_{\text{vin1}}$ ($100\text{ k}\Omega$)** (from Stage 1, Branch C) and twist/solder it to one leg of **$R_{\text{vin2}}$ ($15\text{ k}\Omega$)**.
   * Connect that **middle junction** $\to$ **ESP32 `GPIO 34`**.
   * Connect the **free leg of $R_{\text{vin2}}$ ($15\text{ k}\Omega$)** $\to$ **Master `GND`**.
2. **Battery Voltage Sense (`GPIO 35`)**:
   * Connect one leg of **$R_{\text{bat1}}$ ($100\text{ k}\Omega$)** to the **10A Fuse output** (same point as `IRF4905` Drain).
   * Twist/solder the other leg of **$R_{\text{bat1}}$** to one leg of **$R_{\text{bat2}}$ ($22\text{ k}\Omega$)**.
   * Connect that **middle junction** $\to$ **ESP32 `GPIO 35`**.
   * Connect the **free leg of $R_{\text{bat2}}$ ($22\text{ k}\Omega$)** $\to$ **Master `GND`**.

---

### Stage 6: Peltier Module & LC Filter (`GPIO 25` & $Q_1$)
1. Connect **Peltier Red Wire (`+`)**, **$470\ \mu\text{F}$ Capacitor longer leg (`+`)**, and **$D_{\text{tec}}$ (`SBD1045LCT`) Cathode (center leg)** $\to$ **`+12V Main System Bus`**.
2. Connect **Peltier Black Wire (`–`)**, **$470\ \mu\text{F}$ Capacitor shorter leg (`–`)**, and **Inductor $L_1$ Lead 1** together at an isolated junction.
3. Connect **Inductor $L_1$ Lead 2** and **$D_{\text{tec}}$ Anode (outer leg(s))** $\to$ **`IRLZ44N` $Q_1$ Pin 2 (DRAIN, center leg)**.
4. Connect **`Q_1` Pin 3 (SOURCE, right leg)** $\to$ **Master `GND`**.
5. Solder **$10\text{ k}\Omega$ ($R_{\text{pd1}}$)** between **`Q_1` Pin 1 (GATE, left leg)** and **`Q_1` Pin 3 (SOURCE / `GND`)**.
6. Solder **$150\ \Omega$ ($R_{\text{g1}}$)** between **ESP32 `GPIO 25`** and **`Q_1` Pin 1 (GATE)**.

---

### Stage 7: Hot Blower (`7530`) & Cold Blower (`5010`) (`GPIO 26` & `GPIO 27`)
1. **7530 Hot Fan ($Q_2$)**:
   * Connect **Hot Fan Red Wire (`+`)** + **`1N5819` Cathode (silver band)** $\to$ **`+12V Main System Bus`**.
   * Connect **Hot Fan Black Wire (`–`)** + **`1N5819` Anode (no band)** $\to$ **`IRLZ44N` $Q_2$ Pin 2 (DRAIN, center leg)**.
   * Connect **`Q_2` Pin 3 (SOURCE, right leg)** $\to$ **Master `GND`**.
   * Solder **$10\text{ k}\Omega$ ($R_{\text{pd2}}$)** between **`Q_2` Pin 1 (GATE)** and **Master `GND`**.
   * Solder **$150\ \Omega$ ($R_{\text{g2}}$)** between **ESP32 `GPIO 26`** and **`Q_2` Pin 1 (GATE)**.
2. **5010 Cold Fan ($Q_3$)**:
   * Connect **Cold Fan Red Wire (`+`)** + **`1N5819` Cathode (silver band)** $\to$ **`+12V Main System Bus`**.
   * Connect **Cold Fan Black Wire (`–`)** + **`1N5819` Anode (no band)** $\to$ **`IRLZ44N` $Q_3$ Pin 2 (DRAIN, center leg)**.
   * Connect **`Q_3` Pin 3 (SOURCE, right leg)** $\to$ **Master `GND`**.
   * Solder **$10\text{ k}\Omega$ ($R_{\text{pd3}}$)** between **`Q_3` Pin 1 (GATE)** and **Master `GND`**.
   * Solder **$150\ \Omega$ ($R_{\text{g3}}$)** between **ESP32 `GPIO 27`** and **`Q_3` Pin 1 (GATE)**.

---

### Stage 8: Temperature Probes, OLED Display & Push Buttons
1. **3× DS18B20 Temperature Probes**:
   * Connect all 3 **Red wires** together $\to$ **ESP32 `3.3V`** pin.
   * Connect all 3 **Black wires** together $\to$ **Master `GND`**.
   * Connect all 3 **Yellow (Data) wires** together $\to$ **ESP32 `GPIO 4`**.
   * Solder the **$4.7\text{ k}\Omega$ pull-up resistor ($R_{\text{pullup}}$)** between **ESP32 `3.3V`** and **ESP32 `GPIO 4`**.
2. **0.96" I2C OLED Display**:
   * `VCC` $\to$ **ESP32 `3.3V`**
   * `GND` $\to$ **Master `GND`**
   * `SDA` $\to$ **ESP32 `GPIO 21`**
   * `SCL` $\to$ **ESP32 `GPIO 22`**
3. **3× Push Buttons (Temp Up, Temp Down, Mode/Lock)**:
   * Connect one leg of each button $\to$ **Master `GND`**.
   * Connect the other leg of Button 1 (Up) $\to$ **ESP32 `GPIO 18`**.
   * Connect the other leg of Button 2 (Down) $\to$ **ESP32 `GPIO 19`**.
   * Connect the other leg of Button 3 (Mode/Lock) $\to$ **ESP32 `GPIO 23`**.
