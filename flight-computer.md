# Flight computer

The flight computer groups the rocket's electronics, below the ejection system. This section provides a **mechanical base**: a mount with room for a 9 V battery, a buzzer and an electronic board, and a button placed a little higher.

![The flight computer on the carbon rods, seen from the board side and from the buzzer side](images/flight-computer/overview.png)

*The flight computer mounted on the carbon rods. The green board is a prototype board, shown as an example.*

> **The electronic board is not provided.** The one in this rocket was made by hand and is not published. Sorry.

## The mount

The mount is the main part. It is screwed onto a [plate](structure.md) and the four carbon rods pass through it.

![The mount alone, with its slots for the board, the battery and the buzzer](images/flight-computer/mount-alone.png)

*The mount alone, with the 2 buzzer holes that go through the wall.*

| Slot | Dimensions | Attachment |
| --- | --- | --- |
| Electronic board | 50 × 70 mm, holes spaced 47 × 67 mm apart | 4 M2 screws |
| 9 V battery | 26.5 × 17.5 mm, open on both sides | Slid between the mount and the plate |
| Buzzer | Holes spaced 39.7 mm apart | 2 M2 screws and 2 backing mounts |

## Composition

![Exploded view of the flight computer, with the parts and screws](images/flight-computer/exploded-view.png)

*Exploded view. The wires are not shown in full.*

| Part | Color | Role |
| --- | --- | --- |
| Mount | Blue | Carries the board, the battery and the buzzer |
| Plate | Light green | Clamps onto the rods and carries the mount |
| Retainer | Purple | Connects the top of the mount to the four rods |
| Backing mounts (× 2) | Turquoise | Receive the buzzer screws |
| Button mount | Orange | Holds the button between two rods |
| Buzzer, 9 V battery and connector | Actual colors | Off-the-shelf components |
| Prototype board | Dark green | Example, to be replaced with your own board |



## The button

The button is placed above the flight computer, facing the outside of the rocket. Its mount slides onto two carbon rods. The button goes through a 13.5 mm hole and is locked with its nut.

![The button and its mount, seen from the outside and the inside](images/flight-computer/button.png)

*The button seen from the outside, then from the inside.*

For example, it can be used to turn on the electronics once the rocket is closed. In that case, you need a button that stays pressed, or a board that keeps the power on.

## What the board does

- **Detect the highest point of the flight,** for example with a pressure sensor and an accelerometer.
- **Control the servo** that releases the parachute: [see the parachute ejection](parachute-deployment.md).
- **Drive the buzzer,** to indicate the state of the rocket and help find it after landing.
- **Adapt the battery voltage** to that of the servo and the sensors.

## The program

The program runs on an Arduino Nano board. It tracks the flight and releases the parachute by itself, when the rocket starts to come back down.

1. **Arming:** at power-on, the servo moves to the locked position. The red "parachute armed" LED turns on and the buzzer beeps twice.
2. **Sensor check:** the program checks the pressure sensor and the accelerometer, and calibrates the gyroscope. The rocket must stay still. If there is a problem, the buzzer beeps three times and the program stops there.
3. **Waiting for liftoff:** it monitors the acceleration. Liftoff is detected when five measurements exceed 1.8 g.
4. **Flight tracking:** it calculates the altitude from the pressure and keeps the highest point reached.
5. **Ejection:** when several measurements confirm that the rocket is more than 2 m below this point, the servo releases the parachute. This detection only starts 3 seconds after liftoff, to avoid opening too early. If no descent is detected, the parachute still comes out after 9 seconds.
6. **Recovery:** 5 seconds after ejection, the buzzer and a red LED start looping to help find the rocket.

Before each flight, you must set in the program the pressure measured at the launch site, as well as the 3 and 9 second durations according to the flight simulation. The flight data is not recorded: writing to the SD card is disabled.

The program is available here: [See the program](Software%20development/Main-program/Main-program.ino)

## Assembly

1. Install the 4 M2 inserts in the plate, then clamp the plate onto the rods.
2. Screw the buzzer onto the mount, with the 2 backing mounts. The screw heads are behind the board, so the buzzer is installed first.
3. Screw the board onto the mount with 4 M2 screws.
4. Slide the mount onto the rods, then screw it onto the plate with 4 M2 screws.
5. Slide the retainer onto the rods and screw it to the top of the mount with 2 M2 screws.
6. Install the button on its mount, then slide the assembly onto two rods.
7. Make the connections, then slide the 9 V battery into its housing.

## Advantages

- **Open to other boards:** any 50 × 70 mm board with the same holes can be installed without modifying the mount.
- **Compact:** the board, the battery and the buzzer fit on a single part.
- **Can be disassembled:** everything is screwed, without glue.
- **No drilling of the rods:** the assembly uses the same plate as the rest of the structure.

## Disadvantages

- **Battery housing without clearance:** it is exactly the size of a 9 V battery. You may need to enlarge it slightly depending on the printer.
- **Battery free on the sides:** it must be secured, for example with a tie, so that it does not disconnect during the flight.
- **Button mount not locked in height:** it slides on the rods and must be immobilized.
- **Opening needed in the tube:** it is not yet drawn in the 3D model, and one is needed to reach the button.
- **A single battery:** if it disconnects or runs out, the parachute does not come out.
- **Difficult to assemble:** the board is very narrow and soldering several components becomes complicated.

## 3D files

The parts to print are in the `Body development/3D files/flight_computer` folder:

- `flight_computer_mount.step`: the mount;
- `flight_computer_retainer.step`: the retainer;
- `buzzer_backing_mount.step`: print 2 copies;
- `button_mount.step`: the button mount.

## Required materials

The list of materials used for this system is available here: [See the materials list](shopping-list.md)

---

[← Previous: Motor section](motor-section.md) | [Back to README](README.md) | [Next: Parachute deployment →](parachute-deployment.md)
