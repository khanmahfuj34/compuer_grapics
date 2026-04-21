# 🏛️ Daffodil International University — 3D Campus Scene
### Computer Graphics Project | OpenGL / GLUT / C

<p align="center">
  <img src="https://img.shields.io/badge/Language-C-blue?style=for-the-badge&logo=c"/>
  <img src="https://img.shields.io/badge/Graphics-OpenGL%20%2F%20GLUT-red?style=for-the-badge&logo=opengl"/>
  <img src="https://img.shields.io/badge/Math-GLU%20%2F%20libm-green?style=for-the-badge"/>
  <img src="https://img.shields.io/badge/Platform-Windows%20%2F%20Linux-lightgrey?style=for-the-badge"/>
</p>

---

## 📌 Project Overview

This project is a **real-time, interactive 3D visualization of Daffodil International University (DIU) campus** built entirely using **OpenGL, GLUT, and GLU** in the C programming language. It simulates a detailed university campus environment with buildings, gates, roads, trees, a sports field, lighting, and a first-person camera system — all rendered with classic OpenGL immediate-mode rendering.

The project demonstrates a wide range of **computer graphics concepts** including 3D geometry construction, hierarchical scene modeling, perspective projection, Phong lighting, camera manipulation, and real-time keyboard interaction.

---

## 📁 Project Structure

```
compuer_grapics/
│
└── 2.c          # Main and only source file — full 3D campus scene
```

---

## ✨ Features & Achievements

### 🎥 1. First-Person 3D Camera System
- Full **yaw (left/right)** and **pitch (up/down)** camera rotation
- Smooth **forward/backward movement** along the camera's look direction
- **Vertical up/down movement** for aerial perspective
- Configurable **pitch clamping** (`±1.5 rad`) to prevent gimbal flipping
- Uses `gluLookAt()` with dynamically computed direction vectors from trigonometric yaw/pitch

### 💡 2. Phong Lighting Model
- **GL_LIGHT0** positioned at `(-20, 30, 20)` simulating sunlight
- Ambient light (`0.5, 0.5, 0.5`) for soft global illumination
- Diffuse light (`0.8, 0.8, 0.8`) for directional surface shading
- **GL_COLOR_MATERIAL** enabled so geometry colors respond naturally to lighting
- Selective `glEnable/glDisable(GL_LIGHTING)` for 2D overlays like text and line art

### 🌳 3. Realistic Tree Models
- Custom `drawTree(tx, tz)` function
- **Brown tapered cylinder trunk** using `gluCylinder()` (base radius 0.6, top 0.4, height 5 units)
- **Green sphere foliage** using `glutSolidSphere()` placed atop the trunk
- Trees placed at arbitrary world-space positions for natural distribution

### 🏢 4. Modern Academic Building Complex (`drawMainAcademicComplex`)
The centerpiece architecture consists of **three modernist tower blocks** and a **cylindrical atrium building**:

#### Tower Blocks (`drawModernTower`)
- **Left wing**: 14×12 footprint, 34 units tall — mimics a tall academic wing
- **Right wing**: 12×11 footprint, 30 units tall
- **Rear academic block**: 48×11 footprint, 24 units tall — long rear structure
- Each tower features:
  - **Hollow front entrance** with a double-door void
  - **Teal/blue entrance frame trim**
  - **White double doors** with decorative panel groove lines
  - **Gold door handle points**
  - **Blue window bands** per floor (looping from above door level to near roof)
  - **Horizontal slab lines** marking each floor on the facade
  - **Overhanging flat roof slab** with slight grey edge

#### Cylindrical Atrium Block
- **9-unit radius**, **18 units tall** cylinder approximated with quad strips (4° segments)
- Front **entrance arc opening** (±12° door angle)
- **Blue teal window panels** at each floor level, spaced every 11° around the circumference
- **Horizontal floor ring lines** rendered as `GL_LINE_LOOP`s for a realistic multi-storey facade
- **Top cap disk** using `gluDisk()`

### 🏫 5. Hollow Wing Building (`drawHollowWing` + `drawWindows`)
- Secondary building model with a **doorway opening cut into the front facade**  
- Three separate front wall quads simulate an arch-less entrance gap
- Back, left, right walls and roof fully rendered
- Interior floor drawn at slight elevation
- **Grid of blue windows** applied as an overlay pass using `drawWindows()`

### 🚧 6. Campus Boundary Wall System (`drawBoundary`)
- **Perimeter compound wall** surrounding the entire campus
- **Front wall split** with a central gate opening (±8 units gap)
- **Left and right side walls** running full campus depth
- **Rear wall** fully closed
- Wall thickness `0.35f` with top-cap faces for realism
- Rendered with grey concrete color

### 🚗 7. Campus Road System (`drawRoad`)
- **Central asphalt road** from the main gate to the campus interior
- **Concrete shoulder strips** flanking the road
- **Centre dashed guideline** simulating road lane marking
- Road rendered slightly above ground (`y = 0.02`) to prevent z-fighting

### 🚪 8. Monumental Main Gate (`drawMainGate` + `drawGateLeaf`)
A photo-inspired double-gate assembly:

#### Portal Frame
- **Tall grey concrete pillars** (left and right), 9.5 units high
- **Top cross-beam** spanning the full 16-unit gate width
- **White double door panels** with golden door handle quads
- **Brown door trim** — horizontal beam above doors and central door divider

#### Decorative Gate Leaves (`drawGateLeaf`)
- Called for left (`side = -1`) and right (`side = +1`) leaves
- **Blue teal frame bars** (outer side and inner seam bars, bottom and mid rails)
- **Curved top arc** rendered as a `GL_LINE_STRIP` with a parabolic profile
- **10 vertical rods** with variable heights following the arc curve
- **Gold ornamental sine-wave strip** near the center seam

### 🏟️ 9. Smart City Sports Field Zone (`drawSmartCityFieldZone`)
- **Rectangular green grass field** (62×32 units)
- **Alternating turf stripe pattern** (10 strips) for a mowing effect, using two slightly different greens
- **Pale perimeter path** surrounding the field (aerial road ring)
- **White center line** marking
- **Two goal posts** (`drawGoalPost`) — one standard-size, one smaller — rendered as `GL_LINE_LOOP` + back-support lines
- **Hedge shrub rings** (`drawFieldHedgeRing`) of small green spheres around the perimeter
- Additional **shrub belts** flanking the field sides
- **Back approach path** (`drawPathSegment`) connecting the field to the main campus interior

### 🔵 10. Ground Decorative Motif (`drawGroundMotif`)
- **Concentric colored disk** design rendered flat on the ground
- Three-ring bull's-eye: Teal → Yellow → Orange-red
- Uses `gluDisk()` with different outer radii

### 🛤️ 11. Diagonal Path Segments (`drawPathSegment`)
- Generic utility for drawing **arbitrary-direction flat path quads**
- Computes perpendicular normal from direction vector for correct width orientation
- Used for connecting field paths to main campus areas

### 🌿 12. Low-Profile Front Blocks (`drawLowFrontBlock`)
- Wide, shallow structures placed near the front of the campus
- White body with **blue flat roof band** slightly overhanging the walls

### 🌲 13. Large-Scale Ground & Greenery
- 200×200 unit **grass ground plane** (light green)
- Tree clusters via `drawTree()` for campus perimeter

### ✍️ 14. 3D Stroke Text System (`drawText`)
- Uses **GLUT stroke font** (`GLUT_STROKE_ROMAN`) for world-space 3D text
- Scaled down with `glScalef(0.015)` and thickened with `glLineWidth(3.0)`
- Lighting disabled during text render for sharp solid appearance

---

## 🎮 Controls

| Key | Action |
|-----|--------|
| `W` | Move **forward** (along camera direction) |
| `S` | Move **backward** |
| `A` | Rotate camera **left** (yaw −) |
| `D` | Rotate camera **right** (yaw +) |
| `Q` | Move camera **up** |
| `E` | Move camera **down** |
| `R` | Look **up** (pitch +) |
| `F` | Look **down** (pitch −) |
| `ESC` | **Exit** the application |

---

## 🛠️ Technologies Used

| Technology | Purpose |
|------------|---------|
| **C (C99/C11)** | Core programming language |
| **OpenGL (GL)** | 3D rendering pipeline |
| **GLUT / FreeGLUT** | Window creation, event loop, input handling, primitive shapes |
| **GLU** | Perspective projection, quadric objects (cylinder, sphere, disk) |
| **libm (`math.h`)** | Trigonometry for camera direction vectors |

---

## 🏗️ How to Build & Run

### Prerequisites
- **Windows**: Install [freeglut](http://freeglut.sourceforge.net/) or use an IDE like **Code::Blocks** / **Dev-C++** with MinGW + freeglut configured
- **Linux**: Install freeglut via package manager

```bash
# Ubuntu / Debian
sudo apt install freeglut3-dev gcc

# Compile
gcc 2.c -o campus -lGL -lGLU -lglut -lm

# Run
./campus
```

```bash
# Windows (MinGW / Code::Blocks)
gcc 2.c -o campus.exe -lfreeglut -lopengl32 -lglu32 -lm

# Run
campus.exe
```

---

## 📐 Scene Architecture

```
World Origin (0, 0, 0)
│
├── Ground Plane          (-100 to +100 on X/Z)
├── Campus Boundary Wall  (halfW=45, front z=29, back z=-72)
├── Main Gate             (z = 29.25)
│   ├── Portal Frame
│   └── Gate Leaves (L + R)
├── Entrance Road         (roadW=5.2, z: 29→10)
├── Smart City Field Zone (X: -31→31, Z: -16→16)
│   ├── Grass Field + Stripes
│   ├── Goal Posts
│   ├── Hedge Shrubs
│   └── Approach Path
├── Main Academic Complex
│   ├── Left Tower        (cx=-24, cz=-34, 34H)
│   ├── Right Tower       (cx=22,  cz=-36, 30H)
│   ├── Rear Block        (cx=0,   cz=-45, 24H)
│   └── Cylindrical Block (r=9, cz=-29, 18H)
└── Trees / Decorative Elements
```

---

## 🎓 Learning Outcomes / Concepts Demonstrated

- ✅ OpenGL immediate-mode rendering (`glBegin/glEnd`)
- ✅ 3D coordinate system and geometric transformations (`glTranslatef`, `glRotatef`, `glScalef`)
- ✅ Matrix stack management (`glPushMatrix / glPopMatrix`)
- ✅ Perspective projection and viewport handling
- ✅ Phong lighting with ambient + diffuse components
- ✅ Surface normals for realistic shading (`glNormal3f`)
- ✅ GLU quadric objects (cylinder, sphere, disk)
- ✅ First-person camera with yaw/pitch control
- ✅ Real-time keyboard event handling (GLUT callbacks)
- ✅ Double buffering (`GLUT_DOUBLE`) to eliminate flickering
- ✅ Z-buffer depth testing (`GL_DEPTH_TEST`)
- ✅ Modular scene graph design (separate draw functions per element)
- ✅ Parametric geometry (path segments, gate leaves, field stripes)
- ✅ World-space 3D text rendering using stroke fonts

---

## 👨‍💻 Author

**Khan Mahfuj**  
📧 mkmahfujkhanms3@gmail.com  
🐙 [github.com/khanmahfuj34](https://github.com/khanmahfuj34)

---

## 📄 License

This project is submitted as an academic assignment for the **Computer Graphics** course.  
© 2026 Khan Mahfuj — All rights reserved.
