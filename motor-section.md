# Motor section

The motor section is at the rear of the rocket. It keeps the motor aligned with the axis, transmits its thrust to the rest of the rocket and carries the fins. The motor slides into a removable part, screwed on from the rear.

![Motor section seen from the rear, with the tube, the fins, the support and the motor mount](images/motor-section/overview.png)

*Motor section seen from the rear. The dimensions come from `rocket_assembly_last_version.step`.*

## Motor

The rocket is designed for a **TSP F35** motor, a single-use solid-propellant motor.

| Specification | Value |
| --- | --- |
| Diameter | 29 mm |
| Length | 95 mm |
| Total mass | 92 g |
| Propellant mass | 42 g |
| Total impulse | 65 N·s |
| Average thrust | 35 N |
| Burn time | 2 s |

*Source: [ThrustCurve](https://www.thrustcurve.org/motors/TSP/F35).*

With this motor, the OpenRocket simulation gives an altitude of about 213 m.

## Composition

![Exploded view of the motor section, from front to rear](images/motor-section/exploded-view.png)

*Exploded view. The motor is shown schematically. The screws and inserts were added for the drawing.*

| Part | Color | Role |
| --- | --- | --- |
| Motor mount | Blue | Holds the motor and stops it at the front |
| Support | Green | Connects the motor mount, the tube, the carbon rods and the fins |
| Ring and fins | Orange | Stabilizes the rocket; slides around the tube |
| M4 threaded inserts (× 8) | Yellow | Provide a strong metal thread in the support |
| M4 countersunk screws (× 8) | Gray | 4 screws attach the motor mount, 4 screws attach the fins |

## How it works

![Section view of the motor section](images/motor-section/section-view.png)

*Section view. The front of the rocket is at the top.*

The motor mount is a tube with an inner diameter of 29.3 mm. At the front, a lip acts as a stop for the motor. At the rear, a flange fits into the support.

During the burn, the thrust passes from one part to the next:

1. The motor pushes on the front stop of the motor mount.
2. The motor mount pulls its flange forward.
3. The flange presses on the support.
4. The support pushes the cardboard tube, which rests on its shoulder, and the four carbon rods, which rest at the bottom of their housings.

![Thrust path, from the motor to the tube and the rods](images/motor-section/thrust-path.png)

*Thrust path. The rear screws hold the motor mount in place, but they do not transmit the thrust.*

## Other motor sizes

The motor mount is the only part to change in order to use a smaller motor. The support, the tube, the fins and the screws stay the same. The maximum diameter is **29 mm**.

![Motor mounts for 29, 24, 18 and 13 mm motors](images/motor-section/motor-mounts.png)

*The current 29 mm part and three example variants for smaller motors. These variants illustrate the idea: they have been neither printed nor tested, and their files are not provided.*

### Motors available below 29 mm

| Diameter | Lengths | Classes | Examples | Variant modeled |
| --- | --- | --- | --- | --- |
| 24 mm | 69 to 228 mm | C to G | TSP D12, D20 (70 mm), E12, E20 (95 mm) | Yes, for 95 mm |
| 20 mm | 88 to 96 mm | D | Quest D5 | No |
| 18 mm | 60 to 81 mm | A to D | Klima A6, B4, C6, D9 (70 mm) | Yes, for 70 mm |
| 13 mm | 45 to 70 mm | A to C | Estes A3T, A10T (45 mm) | Yes, for 45 mm |
| 10 mm | 38 to 62 mm | A to B | Jambol, Ultra | No |
| 6 mm | 26 mm | A | Quest Micro Maxx II | No |

*Motors still in production according to [ThrustCurve](https://www.thrustcurve.org/) data, December 2026. Whether they are sold in France must be checked case by case. Here, class A also includes smaller motors (1/8A to 1/2A).*

### What changes in the part

![Section view of the four motor mounts in the support](images/motor-section/motor-mounts-section.png)

- **The housing:** its diameter is that of the motor, plus 0.3 mm of clearance. The length of the part follows that of the motor.
- **The walls:** the outside of the tube keeps the same diameter, 34.4 mm, to stay fitted in the 35 mm opening of the support. The walls are therefore thicker when the motor is smaller.
- **The front stop:** it keeps a 3 mm lip, as on the original part.
- **The flange:** it is identical, with the same 4 M4 screws.

| Motor | Housing diameter | Wall thickness | Part length |
| --- | --- | --- | --- |
| 29 mm (current part) | 29.3 mm | 2.55 mm | 103.4 mm |
| 24 mm | 24.3 mm | 5.05 mm | 103.4 mm |
| 18 mm | 18.3 mm | 8.05 mm | 78.4 mm |
| 13 mm | 13.3 mm | 10.55 mm | 53.4 mm |

![The four motor mounts seen from the rear, with the motor in place](images/motor-section/motor-mounts-rear.png)

## Assembly

1. Install the 8 M4 inserts in the support: 4 on the side and 4 at the rear.
2. Slide the support into the rear of the tube, with the carbon rods in their housings, until the tube touches the shoulder.
3. Slide the fin ring around the tube and align the holes.
4. Tighten the 4 side screws. They pass through the ring and the tube, then screw into the support.
5. Slide the motor mount into the support and tighten the 4 rear screws.

The motor is installed last, at the launch site, following the manufacturer's instructions.

## Advantages

- **Distributed thrust:** the force passes through surfaces in contact, not through the screws.
- **Removable motor mount:** just remove 4 screws, without touching the fins or the tube.
- **Adaptable:** for a smaller motor, only the motor mount needs to be replaced. See [Other motor sizes](#other-motor-sizes).
- **Replaceable fins:** the ring is screwed on, without glue.
- **A single central part:** the support aligns the motor, the tube, the rods and the fins.

## Disadvantages

- **Mass at the rear:** the motor section moves the center of gravity backward, because the whole system is too heavy.

## Required materials

The list of materials used for this system is available here: [See the materials list](shopping-list.md)

## Photos of the structure

<p>
  <img src="images/motor-section/photo-rear-on-axis.jpeg" alt="Photo of the rear of the rocket" width="49%">
  <img src="images/motor-section/photo-rear-angled.jpeg" alt="Photo of the rear of the rocket" width="49%">
</p>

---

[← Previous: Structure](structure.md) | [Back to README](README.md) | [Next: Flight computer →](flight-computer.md)
