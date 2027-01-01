<div align="center">

**English** | [Italiano](README.it.md)

<img src="docs/images/dubai-logo.png" alt="Metal Slug 8: Dubai" width="560">

# Metal Slug 8: Dubai

**A fan-made spiritual sequel, set in the Dubai of the future.**

Six missions, twelve areas, new enemies and bosses, sixteen songs. Alone or with a friend.

*An unofficial fan project. This is not an SNK game. [Read the notes on trademarks and rights](#trademarks-and-rights).*

<img src="docs/images/dubai-jlt.png" alt="The metro serpent in the night of Jumeirah Lakes Towers" width="800">

</div>

## The game

Dubai has been overrun by soldiers, androids and war machines. You start at sunset in Downtown and end in a storm on top of the Burj Al Arab,
running and gunning as in the classic Metal Slug games.

**Metal Slug 8: Dubai is a spiritual sequel.** It follows the style, the controls and the pace of the series, but it is not an official
chapter: the number 8 was chosen by the author of this project, not by SNK.

- **Twelve new areas**, from the beach to the metro, from a city buried in the desert to a robot factory.
- **Six giant bosses** and a golden supercar that transforms.
- **New enemies:** androids with rifles, sabres, shields, rocket launchers or jetpacks, drones, robot dogs and hover tanks.
- **Old acquaintances:** soldiers, Bedouins on camels, miners, and prisoners to set free.
- **Sixteen songs**, one for every place and every boss.
- **A new final scene** and staff roll.
- **Wide screen**, smooth movement and two players.

## The missions

| | | |
| :---: | :---: | :---: |
| <img src="docs/images/dubai-missione-1.png" alt="Downtown at sunset" width="270"><br>**1. Downtown**<br>Sunset below the tallest tower in the world | <img src="docs/images/dubai-missione-2.png" alt="The boatyard of the Marina" width="270"><br>**2. Dubai Marina**<br>The beach, the giant wheel and the yachts | <img src="docs/images/dubai-missione-3.png" alt="The towers of JLT at night" width="270"><br>**3. Jumeirah Lakes Towers**<br>The metro and the towers, by night |
| <img src="docs/images/dubai-missione-4.png" alt="Solar panels in the desert" width="270"><br>**4. The desert**<br>The buried city and the road to Jebel Ali | <img src="docs/images/dubai-missione-5.png" alt="The workshops of Al Quoz" width="270"><br>**5. Al Quoz**<br>The android factory and the workshops | <img src="docs/images/dubai-missione-6.png" alt="Jumeirah Road at sunrise" width="270"><br>**6. Burj Al Arab**<br>Jumeirah Road, the hotel and the helipad in the storm |

## The enemies

Drawn for this game:

| | | |
| :---: | :---: | :---: |
| <img src="docs/images/dubai-nemico-fucile.png" alt="Rifle android" height="110"><br>**Rifle android**<br>The basic infantry of the robot army | <img src="docs/images/dubai-nemico-sciabola.png" alt="Sabre android" height="110"><br>**Sabre android**<br>Runs at you with a glowing blade | <img src="docs/images/dubai-nemico-scudo.png" alt="Shield android" height="110"><br>**Shield android**<br>Advances behind its shield and shoots |
| <img src="docs/images/dubai-nemico-razzi.png" alt="Rocket android" height="110"><br>**Rocket android**<br>Carries a launcher on its shoulder | <img src="docs/images/dubai-nemico-jet.png" alt="Jetpack android" height="110"><br>**Jetpack android**<br>Attacks from the air | <img src="docs/images/dubai-nemico-cane.png" alt="Robot dog" height="110"><br>**Robot dog**<br>Fast and low, it leaps at you |
| <img src="docs/images/dubai-nemico-drone.png" alt="Combat drone" height="110"><br>**Combat drone**<br>Hunts from above | <img src="docs/images/dubai-nemico-carro.png" alt="Hover tank" height="110"><br>**Hover tank**<br>Hovers above the ground, with a big gun | <img src="docs/images/dubai-nemico-supercar.png" alt="Golden supercar" height="110"><br>**Golden supercar**<br>A mid-boss on legs, on Jumeirah Road |

**Old acquaintances from Metal Slug 2:**

- Soldiers with rifles, shields and mortars
- Bedouins with scimitars, on foot and on camels, and the man in the turban who leads them
- Green tanks, clawed crawlers, armoured fortresses and covered wagons
- Miners, who are civilians: they work and run away

## The bosses

<img src="docs/images/dubai-boss.png" alt="The six bosses: falcon, kraken, serpent, scorpion, giant and genie">

| Mission | Boss |
| :--- | :--- |
| Downtown | **The falcon**, a mechanical bird of prey that throws steel feathers |
| Dubai Marina | **The kraken**, an iron monster that rises from the water |
| Jumeirah Lakes Towers | **The serpent**, a metro train that has come alive |
| The desert | **The scorpion**, a robot with claws and a poisonous tail |
| Al Quoz | **The giant**, built from cranes and containers |
| Burj Al Arab | **The mechanical genie**, the last fight above the sea |

<div align="center">
<img src="docs/images/dubai-deserto.png" alt="The scorpion in the desert" width="800">
</div>

## How to play

**You need your own copy of the Metal Slug 2 ROM** (`mslug2.zip`, NGM-2410): the game needs it to run. It is not in this repository and is not
provided.

1. Put the file into `ROM\mslug2.zip`.
2. Build the game with Visual Studio 2022, Git and Python 3.10 or newer. The first build downloads SDL3:

   ```
   python tools/dev.py build --configure --target MSlug2
   ```

   If it says that a file cannot be found, `cmake` is not in the PATH: use the "x64 Native Tools Command Prompt for VS 2022" from the Start
   menu. The [full guide](docs/dubai.md) is in Italian.
3. Double-click `Gioca Metal Slug 8 Dubai.cmd`.

| Key | Gamepad | Action |
| :--- | :--- | :--- |
| Arrows | D-pad or left stick | Move and aim |
| **Z** | X | Shoot |
| **X** | A | Jump |
| **C** | B | Throw a grenade |
| **5** | Back | Insert a coin |
| **Enter** | Start | Start |
| **F2** | | Choose a mission |
| **F9** | | Wide screen |
| **F11** | | Full screen |
| **Esc** | | Quit |

## Trademarks and rights

**Metal Slug 8: Dubai is a fan project, made out of passion. It is not an official product and has no connection with SNK.**

### No connection with SNK

This project is not made, commissioned, approved, authorised, sponsored or supported by SNK CORPORATION, by any related company, or by the
people who worked on the original games. The title "Metal Slug 8" is a tribute to the series: it does not denote an official chapter, does not
announce an SNK game, and is not to be confused with SNK's present or future products.

### Trademarks and logos

*Metal Slug*, *Neo Geo*, *SNK*, and the related names and logos are trademarks of their respective owners. The author of this project **does not
own them**, has no licence to use them, and claims no rights to them. The logo at the top of this page is a reworked version of the original
one: its "Metal Slug" part still belongs to its rights holders. The trademarks appear only to show which series inspired the game.

### What belongs to others

The characters, weapons, vehicles, soldiers, animations, some of the sounds and the original program of *Metal Slug 2* belong to their
respective owners. The engine is a translation of that program, and some of these elements can be seen in the screenshots. This project does not
transfer any rights to that material to anyone.

### The ROM is not included

This repository does not contain the ROM of *Metal Slug 2* and does not explain where to find it. Please do not ask for it. Anyone who wants to
play must use a copy that they have the right to use under the laws of their country.

### Places, people and events

The story is fictional and set in an imaginary future. Dubai, its districts, buildings, hotels, means of transport and other recognisable
names serve only as a setting. Their owners and operators, and the local authorities, are not involved and have not approved the game. Any
resemblance to real people or events is coincidental. The game does not mean to offend any country, people, culture or religion.

### No warranty

The game is provided as it is, without warranty of any kind. Anyone who builds and uses it does so at their own risk.

### Licence

The [MIT License](LICENSE) covers the code of MS2EX and its contributors. It gives no rights to *Metal Slug*, its graphics, its music, its
characters or its trademarks.

### For rights holders

If you hold rights to something shown here and would like it corrected or removed, please contact the author through the GitHub profile
[0xDonnie](https://github.com/0xDonnie).

*These notes explain the nature of the project. They are not legal advice. If the two versions differ, the English one applies.*

## Credits

- **Concept and game:** 0xDonnie
- **Pictures of the new maps, bosses and enemies:** made with ChatGPT and reworked for the game
- **Songs:** made with AI
- **Engine:** [MS2EX](https://github.com/Andreas711/MS2EX) by Andreas711 and contributors, under the [MIT License](LICENSE). [Engine documentation](docs/ms2ex.md)
- **Metal Slug 2:** SNK, 1998

<div align="center">
<img src="docs/images/0xdonnie.gif" alt="0xdonnie" width="320">
</div>
