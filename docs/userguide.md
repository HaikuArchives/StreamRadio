![icon](icon.png)
# StreamRadio user guide

StreamRadio is an open-source native Haiku internet radio player created by Fishpond and currently maintained at HaikuArchives. It allows users to find, add, manage and listen to online radio stations.

---

#### Index
*	[Installation](#part_install)
*	[First run](#part_first_run)
*	[Adding stations](#part_add_station)
*	[Start/Stop streaming and managing stations](#part_start)
	*	[Managing stations](#part_manage)
	*	[The station panel](#manage_panel)
	*	[Adding a station using Shoutcast URL](#manage_add)
	*	[Checking a station](#manage_check)
	*	[Removing a station](#manage_delete)


## Installation <a name = "part_install"></a>

StreamRadio is available through HaikuDepot.

StreamRadio can also be built from the source available at [HaikuArchives](https://github.com/HaikuArchives/StreamRadio). It depends on libxml2 (installable with *pkgman install devel:libxml2* from Terminal).

Bugs and enhancement issues can be filed at that same HaikuArchives page. Help with translations is welcome at [Polyglot](https://i18n.kacperkasper.pl/projects/29).


## First run <a name = "part_first_run"></a>

![FirstRun](screenshots/00_First_run_Alert.png)
 
When StreamRadio is launched for the first time, you'll see an alert, telling you that a folder "Stations" has been created in your "settings" folder. You can link that folder to your Desktop or the Deskbar menu (*ln -s ~/config/settings/Stations ~/config/settings/deskbar/menu/*) to conveniently play stations directly.

![FirstRun](screenshots/01_First_run_GUI.png)

After acknowledging that alert, an empty window opens, as you haven't added any radio stations yet. To begin, choose *Search | Find stations...* from the menu.


## Adding stations <a name = "part_add_station"></a>

![AddNewStation](screenshots/02_Add_New_Stations_1.png)

StreamRadio uses the [Community Radio Browser](http://www.radio-browser.info) as a service that provides a list of online radio stations. Click on the ![Web](bnWeb.png) icon at the bottom left of the window to open the homepage of that service.

**Note:** HTML Live Streaming (HLS) isn't supported yet, so if your search doesn't return the stations you were expecting, it's probably using this protocol. Most stations of the BBC, for example, are among those.


### Search by
This menu allows you to select your search criteria: *Name*, *Tag*, *Language*, or *Country*


### Search for
If you search by *Name* you'll enter a search term in the text box and click the ![SearchIcon](bnSearch.png) icon or hit <kbd>Enter</kbd> to start your search. If you search by another criteria, you'll select a *Tag*, *Language*, or *Country* from the popup menu.

The search may take some seconds.

![NewStation](screenshots/03_Add_New_Stations_2.png)

The results appear in the box below. Select your preferred station, then click *Add* or double-click to add it to your list of stations in the main window. You can continue searching and adding stations like this.

When adding a station, it is probed to make sure it's ready for playback. This, too, may take a few seconds.

When you're finished you can close the *Find stations* window.


## Start/Stop streaming and managing stations <a name = "part_start"></a>

![Play](screenshots/04_Play_a_station.png)  

To start streaming a station, simply double-click it. The little square on the station's icon will become a triangle to indicate "Play". The status bar will show the name of the station and the song currently playing.

Double-click again, and the overlay symbol turns back to a square, indicating "Stop".

You can listen to several streams simultaneously and adjust their individual volume with their volume slider. The option *App | Allow parallel playback* has to be checkmarked for that.


### Managing stations <a name = "part_manage"></a>

The main window shows the list of stations you have added. It also provides you with some options to manage your radio stations. Note, most items available from the menu bar are also available from a context menu by right-clicking a station in the list.    

![StationInfo](screenshots/05_Station_Info.png)

You can reorder stations via drag and drop.


### The Station Panel <a name = "manage_panel"></a>

The *Station panel* at the bottom of the window can be revealed and hidden by dragging the Split grip between list and panel up or down. The panel allows the user to view and edit a few details about the radio station such as *Name*, *Tag*, *Stream* and *Website* URLs.    
A good thing too, because e.g. name and tags of a station sometimes contain weird characters or are simply wrong or too long.

You can also change a station's logo or add an image if the logo is missing. Simply drag and drop an image onto the logo well, or select the menu item *Station | Choose logo…* to select an image from a file dialog.

Clicking on the ![Web](bnWeb.png) icon opens the homepage of the radio station in your browser.

### Adding a station using the Shoutcast URL <a name = "manage_add"></a>

Instead of searching for a station you can also add a station directly with its Shoutcast URL. Just copy the URL from a website, for example, to your clipboard, and then select *Station | Paste Shoutcast URL*.


### Checking a station <a name = "manage_check"></a>

Choose a station and go to *Station | Check station* to probe it. After a few seconds, the status bar indicates whether the station is broadcasting.


### Removing a station <a name = "manage_delete"></a>

To remove a station from your collection, simply select it and go to *Station | Remove station* or press <kbd>DEL</kbd>.
