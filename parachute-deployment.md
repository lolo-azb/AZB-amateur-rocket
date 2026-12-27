

https://github.com/user-attachments/assets/dfc7b8b3-c636-46e0-ab7a-ceeaa09b125a

# Parachute ejection

## What the system does

The system keeps a spring compressed until ejection. At that moment, a servo pulls out a pin: the spring expands and pushes a piston, whose plate drives the parachute and the nose cone out of the rocket.

![The assembled ejection system, seen from above and below](images/parachute-deployment/assembled-system.png)

*The assembled ejection system, seen from above and below.*

## The parts

![Exploded view of the system, with the parts, screws and inserts numbered](images/parachute-deployment/exploded-view.png)

## How it works

The spring sits between the ejection plate, which is fixed, and the base of the piston, which moves. The locking tab, attached to the piston, passes through the center of the spring and sticks out below the ejection plate.

![Section view of the armed system, with a detail of the piston screw and a detail of the lock](images/parachute-deployment/section-view.png)

*Section view of the armed system. A: the piston screw. B: the spring and the lock.*

This is where the locking happens: the pin passes through the locking tab and rests in the half collar. The servo turns the pinion, which moves the rack and the pin.

![The lock seen from below, with the servo hidden and the rack guide transparent](images/parachute-deployment/lock-from-below.png)

*The lock seen from below. The servo is hidden and the rack guide is transparent.*

### Step 1: armed

The piston is pushed in and the spring is compressed. The pin blocks the locking tab, so the piston cannot rise.

![Step 1, armed: the pin blocks the locking tab and the spring is compressed](images/parachute-deployment/step-1-armed.png)

*Step 1, armed: the pin blocks the locking tab and the spring is compressed.*

### Step 2: unlocked

The servo receives the ejection command. The pinion turns and pulls the rack back, which takes the pin out of the locking tab.

![Step 2, unlocked: the rack moves back and the pin comes out of the locking tab](images/parachute-deployment/step-2-unlocked.png)

*Step 2, unlocked: the rack moves back and the pin comes out of the locking tab.*

### Step 3: ejection

The spring pushes the piston. The pusher plate rises and drives out the parachute and the nose cone together.

![Step 3, ejection: the piston rises; spring: schematic representation](images/parachute-deployment/step-3-ejection.png)

*Step 3, ejection: the piston rises. Spring: schematic representation.*

### Step 4: end of travel

The base of the piston stops against the top of the cylinder. The piston stays in the rocket.

![Step 4, end of travel: the base of the piston stops against the top of the cylinder; spring: schematic representation](images/parachute-deployment/step-4-end-of-travel.png)

*Step 4, end of travel: the base of the piston stops against the top of the cylinder (red circles). Spring: schematic representation.*

## Assembly

- **Inserts:** four M4 inserts and three M2 inserts go into the ejection plate, one M4 insert into the top of the piston and one M2 insert into the end of the rack.
- **Piston:** it enters the cylinder from below, with its locking tab and its axle. The centering ring is attached to the top of the cylinder, then the pusher plate is screwed onto the piston.
- **Lock:** the pin is screwed to the end of the rack and the half collar is screwed under the ejection plate. The guide holds the rack under the plate; it is screwed into the three M2 inserts with three M2 screws.
- **Servo:** the spacers are glued under the ejection plate and the adapters are glued into the spacers. The servo is screwed onto the adapters. The pinion is press-fitted onto its shaft, without glue.
- **Rocket:** the four carbon rods pass through the ejection plate. Around each rod, a TPU sleeve and an ABS pad slide into the housing in the plate. Four M4 screws attach the cylinder to this plate and clamp the rods by pushing on the pads, which holds the whole system. It is the same clamping as on the other plates: [see the structure](structure.md). The assembly sits inside the tube, under the nose cone.
- **Parachute:** it is attached to the four barred openings of the pusher plate.

![Section through one of the 4 M4 screws of the ejection plate, with the ABS pad, the TPU sleeve and a transparent carbon rod](images/parachute-deployment/m4-screw-close-up.png)

*On the left, one of the four M4 screws of the ejection plate, in section: it pushes the ABS pad (blue), which clamps the TPU sleeve (orange) against a carbon rod (transparent gray). On the right, the layout of the four screws.*

## Design choices

- **The pin is perpendicular to the thrust.** The servo pulls it out without having to compress the spring.
- **The pin is held on both sides of the locking tab,** by the rack and by the half collar.
- **The locking tab passes through the center of the spring.** The piston is therefore held along the axis of the thrust.
- **The carbon rods act as rails.** They carry the ejection plate, center the cylinder and guide the pusher plate.
- **The M4 screws of the plate have two functions:** attaching the cylinder and clamping the rods.
- **The cylinder itself stops the piston,** without any extra part.
- **The plate parts are reused for this system.**

## Advantages

- **No pyrotechnic charge:** the ejection is entirely mechanical: no powder, no hot gas near the parachute.
- **Reusable:** nothing is consumed. Just re-arm the spring, which also makes it possible to test the ejection on the ground.
- **Little effort for the servo:** it only pulls out the pin; the spring provides all the thrust.
- **Holds without servo effort:** once the system is armed, the pin holds the piston.
- **Well-guided thrust:** the piston slides in the cylinder and the pusher plate follows the four carbon rods.
- **Easy to reproduce:** most of the parts are 3D printed, with common screws and a common servo.

## Disadvantages

- **No backup system:** everything relies on a single servo and a single pin: if either one jams, the parachute does not come out.
- **Friction on the pin:** the spring constantly pulls the locking tab against the pin, and the servo has to overcome this friction to pull it out.
- **Limited thrust:** it depends only on the spring and decreases as the spring expands.
- **Space required:** the piston and its cylinder take up part of the length of the tube.
- **Many small parts:** the assembly requires care, and the lock needs accurately printed parts.
- **Constant load on the ABS:** as long as the system is armed, the spring presses on the printed parts, which can deform if the wait is long.

## Required materials

The list of materials used for this system is available here: [See the materials list](shopping-list.md)

## Photo of the system's development

<p>
  <img src="images/parachute-deployment/photo-mechanism-evolution.jpeg" alt="Photo of the evolution, with the first version in green" width="49%">
</p>

*Photo of the evolution, with the first version in green.*

## Video and photos of the mechanism

[Watch the ejection video](images/parachute-deployment/video-nose-cone-ejection.mp4)

<p>
  <img src="images/parachute-deployment/photo-servo-pinion-side.jpeg" alt="Photo of the mechanism" width="49%">
  <img src="images/parachute-deployment/photo-servo-rack-side.jpeg" alt="Photo of the mechanism" width="49%">
  <img src="images/parachute-deployment/photo-mechanism-piston-extended.jpeg" alt="Photo of the mechanism" width="49%">
</p>

---

[← Previous: Flight computer](flight-computer.md) | [Back to README](README.md)
