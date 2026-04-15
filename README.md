# DayZ WringWaterMod

Adds the ability to wring water from wet clothing into containers or directly into your mouth.

## Features

- Wring wet clothing into:
  - Water bottles
  - Canteens
  - Cooking pots
  - Jerry cans
  - Radiators

- Wring directly into mouth for emergency hydration

- Water yield depends on clothing wetness:
  - Drenched → highest yield
  - Soaking → medium
  - Wet → low

- Radiators always receive clean water

## Core Mechanics

### Wring into Mouth

- Only available while it is actively raining
- Always produces **clean drinking water**

Rainfall is treated as continuously rinsing the clothing, replacing any contaminated water with fresh rainwater.

This allows safe hydration even if the player was previously in:
- Ocean water
- Streams
- Ponds

However, the action is **only available while rain is actively falling**.

---

### Wring into Container

- Always available (no rain required)
- Produces water based on clothing wetness
- Each wring has a **small chance to introduce contamination (cholera)**

This creates a risk/reward system:

- Small amounts of water can be collected reliably
- Repeated use increases the chance of contamination
- Water should be treated or purified when possible

This mechanic is intentionally unpredictable:
> every wring is a roll of the dice

---

### Radiators

- Radiators always receive clean water
- No contamination is applied

---

## Design Philosophy

This mod introduces a survival mechanic that allows players to extract small amounts of water from wet clothing.

Clothing acts as an imperfect moisture source:
- Produces limited amounts of water
- Is not a replacement for wells or pumps
- May introduce contamination when used repeatedly

Rain acts as a natural purifier, enabling safe direct consumption.

---

## Usage

- Hold wet clothing in your hands
- Look at a valid container → “Wring into Container”
- While raining → “Wring into Mouth”

---

## Compatibility

- Works on vanilla servers
- Does not replace existing water systems
- Compatible with most mods

---

## Planned Features

- External config file
- Adjustable contamination chance
- Expanded container support
- Optional realism settings

---

## Author

Johan

## Version

0.9.0
