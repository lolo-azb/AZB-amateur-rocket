# Structure

The internal structure of the rocket is made of plates guided by 4 carbon rods, 4 mm in diameter. Each plate is held in position on the rods by a clamping system, without drilling or gluing. This section explains how this system works, then its advantages and disadvantages.

![Plate mounted on the 4 carbon rods, with one complete clamping system on the right](images/structure/assembled.png)

*Plate mounted on the 4 rods. Only one clamp is shown complete, on the right.*

## Composition

Under the plate, each rod passes through a hollow boss that contains the clamping system. There are therefore 4 clamps per plate, each made of 4 parts:

| Part | Color | Role |
| --- | --- | --- |
| Countersunk screw | Gray | Creates the clamping force |
| Brass threaded insert | Yellow | Provides a strong metal thread in the boss |
| ABS pad | Blue | Takes the force of the screw and keeps it from damaging the TPU |
| TPU sleeve | Orange | Spreads the load on the rod and grips it without damaging it |

![Exploded view of the clamping system: screw, insert, pad and sleeve](images/structure/exploded.png)

*Exploded view of one clamp.*

## How it works

As it turns in the insert, the screw moves forward and pushes the ABS pad. The pad presses on the TPU sleeve, which is compressed against the rod. The rod is pinched between the side pushed by the screw and the opposite wall of the boss: the friction between the TPU and the carbon is what locks the plate.

The two materials have complementary roles:

- **The rigid ABS takes the force of the screw.** Without the pad, the tip of the screw would turn directly against the TPU and damage it.
- **The flexible TPU spreads the load on the rod.** It follows the shape of the carbon, which avoids concentrating the force on a single point.

![Section view of the clamping system, screw tightened](images/structure/section.png)

*Section view, screw tightened.*

## Assembly

1. Install the threaded insert in the boss.
2. Slide the TPU sleeve and the ABS pad into the housing, with the pad on the insert side.
3. Slide the carbon rod into the sleeve and adjust the height of the plate.
4. Tighten the screw to lock the plate.

![The 4 assembly steps of the clamping system](images/structure/steps.png)

*Assembly steps. Step 4 is shown in section.*

## Advantages

- **Intact rods and structural strength:** the carbon is neither drilled nor glued, so it keeps its full strength.
- **Clean exterior:** the plates are held by the rods, so there is no need to drill the cardboard tube to attach them.
- **Adjustable position:** each plate can be placed at any height.
- **Can be disassembled:** just loosen the screws to move or remove a plate.
- **Protected rods:** the screw never touches the carbon, and the TPU spreads the load on the rod.
- **Durable thread:** the brass insert withstands repeated assembly better than a thread in plastic.
- **Repairable:** the sleeve and the pad are small parts that are easy to replace.

## Disadvantages

- **Held by friction only:** no stop holds the plate if the clamping is insufficient. The hold must be checked with a pull test before the flight.
- **Possible loosening:** the TPU settles over time and vibrations can turn the screw. Check the tightness before every flight.
- **Tightening must be balanced:** too loose and the plate slides; too tight and the TPU is crushed and the pad may break.
- **High part count and weight:** 16 parts and 4 screws to tighten per plate, which adds mass and assembly time.
- **Access to the screws:** they are on the inner side of the plate, so you need to leave room for the tool between the plates.

## Required materials

The list of materials used for this system is available here: [See the materials list](shopping-list.md)

## Photos and videos of the structure

<p>
  <img src="images/structure/photo-carbon-rod-clamping.jpeg" alt="clamping system" width="49%">
  <img src="images/structure/photo-internal-structure.jpeg" alt="assembled rocket" width="49%">
</p>

The versions of the rocket may differ within the project. See the assembly, which is the latest version, here: [latest design](Body%20development/3D%20files/full_rocket_asm/rocket_assembly_last_version.step)

---

[← Previous: Aerodynamics](aerodynamics.md) | [Back to README](README.md) | [Next: Motor section →](motor-section.md)
