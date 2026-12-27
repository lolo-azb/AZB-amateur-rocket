# Aerodynamics

The rocket has to do two things: move through the air with as little drag as possible, and fly straight. Its shape is a compromise between the two, with parts that are simple to make.

![Overview of the rocket](images/aerodynamics/overview.png)

*The dimensions come from `rocket_assembly_last_version.step`. The materials, drag, stability and flight data come from `Rocket predictions.ork` (values read or calculated with OpenRocket).*

## Nose cone

The nose cone opens the way through the air. Its curve meets the tube without an angle, so the air slides along the rocket. It is 126 mm long.

![Nose cone in 3D and in section](images/aerodynamics/nose-cone.png)

## Body

The body is a cardboard tube, 63 mm in diameter and 673 mm long, stiffened by four carbon rods.

## Fins

The fins work like the feathers of an arrow: if the rocket tilts off course, the air pushes on them and straightens it. There are four of them, trapezoidal, made of 3 mm thick ABS and designed as a single part.

![Fins and their dimensions](images/aerodynamics/fins.png)

## Stability

Two points matter:

- the **center of gravity**, the balance point of the rocket;
- the **center of pressure**, the point where the air pushes when the rocket is tilted.

To fly straight, the center of pressure must be behind the center of gravity. The rocket then turns back into the airflow, like a weather vane.

![Center of gravity and center of pressure, without motor](images/aerodynamics/cg_cp_profile.png)

## Advantages and disadvantages

| Choice | Advantages | Disadvantages |
| --- | --- | --- |
| Curved, pointed **nose cone** | Slightly less drag than a cone | Fragile joint between the nose cone and its shoulder |
| Cardboard **body** with carbon rods | Light and easy to find | Sensitive to moisture |
| **Four** trapezoidal **fins** | Single-part fins, very strong | The square edges create a lot of drag |

## Required materials

The list of materials used for this system is available here: [See the materials list](shopping-list.md)

## Photo of the parts

<p>
  <img src="images/aerodynamics/photo-complete-rocket.jpeg" alt="Photo of the mechanism" width="49%">
</p>

---

[Back to README](README.md) | [Next: Structure →](structure.md)
