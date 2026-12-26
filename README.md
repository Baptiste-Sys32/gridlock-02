# Paris-02

An open-world game set in Paris in the autumn of 2002: walk, skate, ride and drive through the real street plan at true scale, about 10 by 9 km. Fork of [GRIDLOCK '02](https://github.com/OminousIndustries/gridlock-02), a New York game in one C++17 file. This fork replaces New York with Paris. It is unfinished: [what is still missing](#not-there-yet).

![The Eiffel Tower across the Seine, with a bridge, traffic and people on the quay](docs/eiffel-tower.jpg)

| Boulevard Saint-Germain | Place des Vosges |
| --- | --- |
| ![A boulevard with shops, benches and plane trees](docs/boulevard.jpg) | ![Brick houses over arcades beside a garden](docs/place-des-vosges.jpg) |
| **The Seine at dusk** | **A rainy night at the foot of Montmartre** |
| ![Two sightseeing boats between the Louvre and the Orsay museum](docs/seine-dusk.jpg) | ![A red windmill with lights, reflected in a wet street](docs/windmill-rain.jpg) |

The pictures come from the game, at the Ultra graphics level.

## What is in it now

- **Streets**: the real streets with their names, real hills, squares, roundabouts, bridges and traffic lights. The riverside road along the Seine is open to cars, as it was in 2002.
- **Houses**: twelve styles, chosen by quarter and street, with shop fronts of 22 trades, cafe terraces and lit windows. Shop names are made up.
- **39 landmarks**: among them the Eiffel Tower, the Louvre, Notre-Dame, the Arc de Triomphe, Sacre-Coeur, the Opera, the Luxembourg garden and the big stations.
- **Montmartre funicular**: walk into a cabin while its doors are open and ride up or down.
- **Catacombs**: the stairs are at Place Denfert-Rochereau, in the eastern of the two toll houses.
- **The Seine**: sightseeing boats, barges, houseboats and a police launch. You can stand on a moving boat and go along with it.
- **Street life**: people on the pavements and in the gardens, traffic, trees, benches and kiosks where the city has them.
- **Things to drive**: cars, vans, motorcycles, scooters, BMX bikes and a skateboard. Parked cars can be taken too. Crashes bend the bodywork, the police give chase, and tricks and crashes can be replayed.
- **Time and weather**: day turns into night, and hour, rain and fog can be set in the options.
- **City map**: street names, landmarks, hospitals and police stations. You can zoom and set a pin.

![The city map of the game with the Seine, parks and street names](docs/city-map.jpg)

## Not there yet

Paris is built in stages. These parts are planned or being built:

- All 16 metro lines and the RER A, with their real routes, station names and today's trains. This is the current work.
- Trams, a cable line, an airport and underground car parks.
- Jobs and races. For now you can only roam.
- More French cars, taxis and buses of 2002.

Some leftovers of New York are still in the game, such as the print on the player's shirt.

## Build and run on Linux

Paris has been tested on Linux only. You need a graphics driver with OpenGL 4.1, Clang, and the development headers of X11, OpenGL and ALSA. On Debian or Ubuntu:

```sh
sudo apt install git clang libx11-dev libgl-dev libasound2-dev libcairo2 libxrandr2
```

Then:

```sh
git clone -b paris https://github.com/Baptiste-Sys32/gridlock-02.git
cd gridlock-02
clang++ -std=c++17 -O2 gridlock.cpp -o paris-02 \
  -lX11 -lGL -lasound -lpthread -ldl -lm
./paris-02
```

Compiling takes a few minutes and needs the `paris/` folder beside `gridlock.cpp`. `libcairo2` draws the lettering and must be there when the game runs. `libxrandr2` is optional: with it the game follows the refresh rate of the monitor, without it the game assumes 60 Hz.

The macOS code is still in the file, but it is untested with Paris. The command for it is at the top of [`gridlock.cpp`](gridlock.cpp).

## Controls

| Key | Action |
| --- | --- |
| W A S D or arrow keys | Move or steer |
| Mouse | Look around |
| F | Get in or out of a vehicle |
| G | Get on or off the skateboard |
| Space | Jump, ollie, hop or handbrake |
| Shift | Sprint, manual or wheelie |
| J K L U I O N M | Tricks on the skateboard, BMX and motorcycle |
| J, K | On foot: punch, kick |
| X | On foot: crouch. At the wheel: hazard lights |
| Q, E | At the wheel: blinkers left and right |
| E | On the skateboard: hold on to the bumper of a car |
| H | Horn |
| R | Put the car back on its wheels |
| B | Radio or music |
| C, V | Change the camera, look back |
| Z | Replay the last trick, stunt or crash |
| M | City map |
| T | Map of the metro and RER. The lines are drawn, trains come later |
| Tab | Show all controls |
| P or Esc | Pause |
| F11 | Full screen |

Keys are taken by their place on the keyboard, so nothing has to be set on a French one: W A S D are Z Q S D there, Q is A, Z is W and M is the comma key. The game shows the letters that are printed on your keys.

## Graphics

The Graphics page is in the title and pause menus. **Auto** chooses a level for the computer. Low, Medium, High and Ultra set everything at once: picture size, shadows, edge smoothing, reflections and how far away houses are drawn in full. Changing a single row turns the level to Custom.

With Auto, Low and Medium the picture gets smaller when the computer cannot keep up. High and Ultra give way much less, so they run slowly on a weak graphics chip. **Traffic** takes cars off the streets. **Benchmark** measures every level, and Auto then uses the result. It can only be started from the title menu.

## Saved game

`~/.local/share/PARIS-02/save.txt`, or `$XDG_DATA_HOME/PARIS-02/save.txt` if that variable is set to an absolute path. The graphics settings and the benchmark result are in the same folder. Saved games of the New York version are in another folder and are not touched.

## How it is made

The game is one C++ file, [`gridlock.cpp`](gridlock.cpp), plus the tables and parts for Paris in [`paris/`](paris/). The game has no picture, model or sound files: streets, houses, vehicles, people, sound effects and music are made by the program when it runs. The street plan is packed into a table of about 1 MB by the Python scripts in the same folder.

The original game and this fork were both written with Claude.

## Map data

Streets, water, parks and names come from [OpenStreetMap](https://www.openstreetmap.org/copyright), © OpenStreetMap contributors. The heights come from IGN, the French mapping agency (RGE ALTI, Licence Ouverte 2.0). The packed table made from them, [`paris/data.inc`](paris/data.inc), is available under the [Open Database License](https://opendatacommons.org/licenses/odbl/1-0/).

Where the street trees, benches, bins, kiosks and other street furniture stand comes from the [open data of the City of Paris](https://opendata.paris.fr), © Ville de Paris. The trees of the state gardens and the drinking fountains come from OpenStreetMap. The packed table, [`paris/things.inc`](paris/things.inc), is under the same licence.

The routes, stations and entrances of the metro come from OpenStreetMap too, © OpenStreetMap contributors. The two tables calculated from them, [`paris/metro.inc`](paris/metro.inc) and [`paris/rooms.inc`](paris/rooms.inc), are under the same licence.

The scripts that made these tables are in [`paris/`](paris/).

## The New York game

The New York version stays on the [`main`](https://github.com/Baptiste-Sys32/gridlock-02/tree/main) branch, with its metro, trams, airport and jobs. It is not developed further here.

## Credits

[GRIDLOCK '02](https://github.com/OminousIndustries/gridlock-02) was made by Claude Opus 5.6 for a test by Bijan Bowen. Driving, skating, crashes, police and sound come from that game.

## License

The code is released into the public domain (The Unlicense). See the [LICENSE](LICENSE) file. The data tables named under Map data are under the Open Database License.
