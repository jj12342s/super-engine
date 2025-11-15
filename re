import math as Math

#Disclaimer: entire class assumes earth is a perfect sphere is not perfect
#Done manualy
class haversine:

    def __init__(self):
        print("Haversine initialized")
    
    def findDistance(self, latitude1, longitude1, latitude2, longitude2):
        radius = 3443.92

        latitude1 = Math.radians(latitude1)
        latitude2 = Math.radians(latitude2)
        longitude1 = Math.radians(longitude1)
        longitude2 = Math.radians(longitude2)

        distLat = (latitude2 - latitude1)/2
        distLon = (longitude2 - longitude1)/2

        pt1 = (Math.sin(distLat))**2
        pt2 = (Math.sin(distLon))**2
        pt3 = (Math.cos(latitude1)) * (Math.cos(latitude2))
        pt4 = pt3 * pt2
        pt5 = Math.sqrt((pt1 + pt4))

        return 2 * radius * Math.asin(pt5)
    
    def routeSum(self, list):
        sum = 0
        for i in range(len(list)-1):
            sum += self.findDistance(list[i][0], list[i][1], list[i+1][0], list[i+1][1])
        return sum
    
    # Probably arbritary, interior angle at the center of the earth from point A to B.
    def findAngle(self, latitude1, longitude1, latitude2, longitude2):
        radius = 3443.92

        latitude1 = Math.radians(latitude1)
        latitude2 = Math.radians(latitude2)
        longitude1 = Math.radians(longitude1)
        longitude2 = Math.radians(longitude2)

        x1 = radius * Math.cos(latitude1) * Math.sin(longitude1)
        y1 = radius * Math.cos(latitude1) * Math.cos(longitude1)
        z1 = radius * Math.sin(latitude1)

        x2 = radius * Math.cos(latitude2) * Math.sin(longitude2)
        y2 = radius * Math.cos(latitude2) * Math.cos(longitude2)
        z2 = radius * Math.sin(latitude2)

        return Math.degrees(Math.acos((x1*x2 + y1*y2 + z1*z2)/radius**2))
import csv
import subprocess
from textual.app import App, ComposeResult
from textual.widgets import Button, Static
from textual.containers import Horizontal


CITIES = [
    ("new_york", "New York"),
    ("rotterdam", "Rotterdam"),
    ("lisbon", "Lisbon"),
    ("rio_de_janeiro", "Rio de Janeiro"),
    ("hamburg", "Hamburg"),
    ("miami", "Miami")
]
#terminal UI organized by OpenAI's GPT-4
class CitySelectorApp(App):
    CSS = """
    Screen {
        align: center middle;
    }
    #buttons {
        layout: horizontal;
        padding: 1;
    }
    """

    def compose(self) -> ComposeResult:
        yield Static("Click cities to build your selection:", id="label")
        yield Static("", id="output")

        # Buttons container
        with Horizontal(id="buttons"):
            for city_id, city_label in CITIES:
                yield Button(city_label, id=city_id)

        yield Button("Submit", id="submit")

    def on_mount(self):
        self.current_selection = []
        self.output = self.query_one("#output", Static)

        # Map IDs to labels for display
        self.id_to_label = {city_id: city_label for city_id, city_label in CITIES}

    def on_button_pressed(self, event: Button.Pressed):
        button_id = event.button.id
        if button_id == "submit":
            final_string = "-".join(self.current_selection)
            self.output.update(f"Final string: {final_string}")

            # Write to CSV
            with open("output.csv", "w", newline="", encoding="utf-8") as csvfile:
                writer = csv.writer(csvfile)
                writer.writerow(["Selection"])
                writer.writerow([final_string])

            # Run visual.py
            subprocess.run(["python", "visual.py"])

            self.current_selection.clear()
        else:
            # Append the label (display name) to the selection
            self.current_selection.append(self.id_to_label[button_id])
            self.output.update("Current: " + "-".join(self.current_selection))


if __name__ == "__main__":
    CitySelectorApp().run()

Selection
New York-Rotterdam

<!DOCTYPE html>
<html>
<head>
    
    <meta http-equiv="content-type" content="text/html; charset=UTF-8" />
    <script src="https://cdn.jsdelivr.net/npm/leaflet@1.9.3/dist/leaflet.js"></script>
    <script src="https://code.jquery.com/jquery-3.7.1.min.js"></script>
    <script src="https://cdn.jsdelivr.net/npm/bootstrap@5.2.2/dist/js/bootstrap.bundle.min.js"></script>
    <script src="https://cdnjs.cloudflare.com/ajax/libs/Leaflet.awesome-markers/2.0.2/leaflet.awesome-markers.js"></script>
    <link rel="stylesheet" href="https://cdn.jsdelivr.net/npm/leaflet@1.9.3/dist/leaflet.css"/>
    <link rel="stylesheet" href="https://cdn.jsdelivr.net/npm/bootstrap@5.2.2/dist/css/bootstrap.min.css"/>
    <link rel="stylesheet" href="https://netdna.bootstrapcdn.com/bootstrap/3.0.0/css/bootstrap-glyphicons.css"/>
    <link rel="stylesheet" href="https://cdn.jsdelivr.net/npm/@fortawesome/fontawesome-free@6.2.0/css/all.min.css"/>
    <link rel="stylesheet" href="https://cdnjs.cloudflare.com/ajax/libs/Leaflet.awesome-markers/2.0.2/leaflet.awesome-markers.css"/>
    <link rel="stylesheet" href="https://cdn.jsdelivr.net/gh/python-visualization/folium/folium/templates/leaflet.awesome.rotate.min.css"/>
    
            <meta name="viewport" content="width=device-width,
                initial-scale=1.0, maximum-scale=1.0, user-scalable=no" />
            <style>
                #map_6244157818ec48d4a999b28f943d1774 {
                    position: relative;
                    width: 100.0%;
                    height: 100.0%;
                    left: 0.0%;
                    top: 0.0%;
                }
                .leaflet-container { font-size: 1rem; }
            </style>

            <style>html, body {
                width: 100%;
                height: 100%;
                margin: 0;
                padding: 0;
            }
            </style>

            <style>#map {
                position:absolute;
                top:0;
                bottom:0;
                right:0;
                left:0;
                }
            </style>

            <script>
                L_NO_TOUCH = false;
                L_DISABLE_3D = false;
            </script>

        
</head>
<body>
    
    
            <div class="folium-map" id="map_6244157818ec48d4a999b28f943d1774" ></div>
        
</body>
<script>
    
    
            var map_6244157818ec48d4a999b28f943d1774 = L.map(
                "map_6244157818ec48d4a999b28f943d1774",
                {
                    center: [0.0, 0.0],
                    crs: L.CRS.EPSG3857,
                    ...{
  "zoom": 2,
  "zoomControl": true,
  "preferCanvas": false,
}

                }
            );

            

        
    
            var tile_layer_d56673e434550bd548537da58dfb3dc3 = L.tileLayer(
                "https://tile.openstreetmap.org/{z}/{x}/{y}.png",
                {
  "minZoom": 2,
  "maxZoom": 6,
  "maxNativeZoom": 6,
  "noWrap": false,
  "attribution": "\u0026copy; \u003ca href=\"https://www.openstreetmap.org/copyright\"\u003eOpenStreetMap\u003c/a\u003e contributors",
  "subdomains": "abc",
  "detectRetina": false,
  "tms": false,
  "opacity": 1,
}

            );
        
    
            tile_layer_d56673e434550bd548537da58dfb3dc3.addTo(map_6244157818ec48d4a999b28f943d1774);
        
</script>
</html>
import folium
import haversine


# Create a map centered on the world (latitude, longitude)
world_map = folium.Map(location=[0, 0], zoom_start=2, min_zoom =2, max_zoom=6)
hvsin = haversine.haversine()
#ai generated style for bigger markers and text
bigger_style = """
            <style>
                .leaflet-marker-icon {
                    transform: scale(2) !important;
                }
                .leaflet-popup-content {
                    font-size: 16px !important;
                }
                .leaflet-tooltip {
                    font-size: 14px !important;
                }
            </style>
        """

world_map.save("real.jpg")

#ai generated ports with info
ports = [

    {"name": "New York", "lat": 40.7128, "lon": -74.0060, "info": "Port of New York - East Coast gateway."},
    {"name": "Rotterdam", "lat": 51.9225, "lon": 4.1437, "info": "Port of Rotterdam - largest port in Europe."},
    {"name": "Lisbon", "lat": 38.7223, "lon": -9.1393, "info": "Port of Lisbon – major container and cruise port on the Iberian Peninsula."},
    {"name": "Rio de Janeiro", "lat": -22.9068, "lon": -43.1729, "info": "Port of Rio de Janeiro – important South American Atlantic port."},
    {"name": "Hamburg", "lat": 53.5511, "lon": 9.9937, "info": "Port of Hamburg – major European port on the North Sea, connects to Atlantic via English Channel."},
    {"name": "Miami", "lat": 25.7617, "lon": -80.1918, "info": "Port of Miami – major cruise and cargo port on the US East Coast."},
]
# Ai generated routes between major ports
routes = {
    "New York": {
        "Rotterdam": [
            [40.7128, -74.0060],  # New York
            [42.0, -65.0],        # East of Nova Scotia
            [45.0, -55.0],        # North Atlantic
            [48.0, -45.0],        # Mid Atlantic
            [50.0, -35.0],        # Approaches to Europe
            [51.0, -15.0],        # North Sea approach
            [51.9225, 4.1437]     # Rotterdam
        ],
        "Lisbon": [
            [40.7128, -74.0060],  # New York
            [38.0, -70.0],        # South of Bermuda
            [36.0, -60.0],        # Central Atlantic
            [35.0, -45.0],        # East Atlantic
            [36.0, -20.0],        # Approaches to Iberia
            [37.5, -12.0],        # Portuguese coast
            [38.7223, -9.1393]    # Lisbon
        ],
        "Rio de Janeiro": [
            [40.7128, -74.0060],  # New York
            [35.0, -75.0],        # South along US coast
            [30.0, -79.0],        # Florida Straits
            [25.0, -80.0],        # Near Miami
            [20.0, -70.0],        # Caribbean Sea
            [10.0, -60.0],        # South of Caribbean
            [0.0, -50.0],         # Equatorial Atlantic
            [-10.0, -45.0],       # South Atlantic
            [-20.0, -43.0],       # Brazilian coast
            [-22.9068, -43.1729]  # Rio de Janeiro
        ],
        "Hamburg": [
            [40.7128, -74.0060],  # New York
            [42.0, -65.0],        # East of Nova Scotia
            [45.0, -55.0],        # North Atlantic
            [50.0, -40.0],        # Mid Atlantic
            [52.0, -20.0],        # Approaches to North Sea
            [54.0, -5.0],         # English Channel
            [54.5, 5.0],          # North Sea
            [53.8, 8.5],          # Elbe River approach
            [53.5511, 9.9937]     # Hamburg
        ],
        "Miami": [
            [40.7128, -74.0060],  # New York
            [38.0, -74.0],        # Off Delaware Bay
            [35.0, -75.0],        # Off Cape Hatteras
            [32.0, -78.0],        # Off Charleston
            [28.0, -79.0],        # Florida coast
            [25.7617, -80.1918]   # Miami
        ]
    },
    "Rotterdam": {
        "New York": [
            [51.9225, 4.1437],    # Rotterdam
            [52.0, -5.0],         # English Channel
            [50.0, -20.0],        # Mid Atlantic
            [48.0, -35.0],        # Central Atlantic
            [45.0, -45.0],        # West Atlantic
            [42.0, -55.0],        # Approaches to North America
            [41.0, -65.0],        # East of Nova Scotia
            [40.7128, -74.0060]   # New York
        ],
        "Lisbon": [
            [51.9225, 4.1437],    # Rotterdam
            [50.0, -5.0],         # Bay of Biscay
            [45.0, -10.0],        # Off Portugal
            [42.0, -12.0],        # North Portuguese coast
            [39.0, -11.0],        # Approaches to Lisbon
            [38.7223, -9.1393]    # Lisbon
        ],
        "Rio de Janeiro": [
            [51.9225, 4.1437],    # Rotterdam
            [45.0, -10.0],        # Off Portugal
            [35.0, -20.0],        # Central Atlantic
            [20.0, -30.0],        # Tropical Atlantic
            [5.0, -35.0],         # Equatorial Atlantic
            [-10.0, -40.0],       # South Atlantic
            [-20.0, -42.0],       # Brazilian coast
            [-22.9068, -43.1729]  # Rio de Janeiro
        ],
        "Hamburg": [
            [51.9225, 4.1437],    # Rotterdam
            [52.5, 5.0],          # North Sea
            [53.5, 7.5],          # German Bight
            [53.8, 8.5],          # Elbe River approach
            [53.5511, 9.9937]     # Hamburg
        ],
        "Miami": [
            [51.9225, 4.1437],    # Rotterdam
            [45.0, -10.0],        # Off Portugal
            [35.0, -25.0],        # Central Atlantic
            [25.0, -40.0],        # West Atlantic
            [20.0, -55.0],        # Caribbean approach
            [23.0, -75.0],        # Bahamas
            [25.7617, -80.1918]   # Miami
        ]
    },
    "Lisbon": {
        "New York": [
            [38.7223, -9.1393],   # Lisbon
            [37.0, -15.0],        # Off Madeira
            [35.0, -30.0],        # Central Atlantic
            [36.0, -45.0],        # West Atlantic
            [38.0, -55.0],        # Approaches to North America
            [39.0, -65.0],        # East of US
            [40.0, -70.0],        # New York approach
            [40.7128, -74.0060]   # New York
        ],
        "Rotterdam": [
            [38.7223, -9.1393],   # Lisbon
            [40.0, -10.0],        # Off Portugal
            [45.0, -8.0],         # Bay of Biscay
            [49.0, -5.0],         # English Channel approach
            [51.0, 2.0],          # North Sea
            [51.9225, 4.1437]     # Rotterdam
        ],
        "Rio de Janeiro": [
            [38.7223, -9.1393],   # Lisbon
            [30.0, -15.0],        # Off Canary Islands
            [20.0, -25.0],        # Tropical Atlantic
            [10.0, -30.0],        # Equatorial Atlantic
            [0.0, -35.0],         # South Atlantic
            [-15.0, -38.0],       # Brazilian basin
            [-22.0, -41.0],       # Rio approach
            [-22.9068, -43.1729]  # Rio de Janeiro
        ],
        "Hamburg": [
            [38.7223, -9.1393],   # Lisbon
            [42.0, -8.0],         # North Spanish coast
            [47.0, -5.0],         # Bay of Biscay
            [50.0, 0.0],          # English Channel
            [52.0, 3.0],          # North Sea
            [53.5, 7.0],          # German Bight
            [53.8, 8.5],          # Elbe approach
            [53.5511, 9.9937]     # Hamburg
        ],
        "Miami": [
            [38.7223, -9.1393],   # Lisbon
            [32.0, -20.0],        # Central Atlantic
            [25.0, -35.0],        # West Atlantic
            [22.0, -50.0],        # Caribbean approach
            [23.0, -70.0],        # Bahamas
            [25.0, -78.0],        # Florida Straits
            [25.7617, -80.1918]   # Miami
        ]
    },
    "Rio de Janeiro": {
        "New York": [
            [-22.9068, -43.1729], # Rio de Janeiro
            [-15.0, -42.0],       # Brazilian coast
            [-5.0, -45.0],        # South Atlantic
            [5.0, -50.0],         # Equatorial Atlantic
            [15.0, -55.0],        # Tropical Atlantic
            [25.0, -60.0],        # Caribbean north
            [30.0, -70.0],        # Bahamas
            [35.0, -72.0],        # US East Coast
            [38.0, -73.0],        # New York approach
            [40.7128, -74.0060]   # New York
        ],
        "Rotterdam": [
            [-22.9068, -43.1729], # Rio de Janeiro
            [-15.0, -40.0],       # Brazilian basin
            [-5.0, -35.0],        # South Atlantic
            [5.0, -30.0],         # Equatorial Atlantic
            [15.0, -25.0],        # Tropical Atlantic
            [25.0, -20.0],        # Central Atlantic
            [35.0, -15.0],        # East Atlantic
            [40.0, -10.0],        # Off Portugal
            [45.0, -5.0],         # Bay of Biscay
            [49.0, 0.0],          # English Channel
            [51.0, 2.0],          # North Sea
            [51.9225, 4.1437]     # Rotterdam
        ],
        "Lisbon": [
            [-22.9068, -43.1729], # Rio de Janeiro
            [-15.0, -38.0],       # Brazilian basin
            [-5.0, -35.0],        # South Atlantic
            [5.0, -30.0],         # Equatorial Atlantic
            [15.0, -25.0],        # Tropical Atlantic
            [25.0, -20.0],        # Central Atlantic
            [32.0, -15.0],        # Off Madeira
            [35.0, -12.0],        # Portuguese approach
            [38.7223, -9.1393]    # Lisbon
        ],
        "Hamburg": [
            [-22.9068, -43.1729], # Rio de Janeiro
            [-15.0, -40.0],       # Brazilian basin
            [-5.0, -35.0],        # South Atlantic
            [5.0, -30.0],         # Equatorial Atlantic
            [15.0, -25.0],        # Tropical Atlantic
            [25.0, -20.0],        # Central Atlantic
            [35.0, -15.0],        # East Atlantic
            [40.0, -10.0],        # Off Portugal
            [45.0, -5.0],         # Bay of Biscay
            [50.0, 0.0],          # English Channel
            [52.0, 3.0],          # North Sea
            [53.5, 7.0],          # German Bight
            [53.8, 8.5],          # Elbe approach
            [53.5511, 9.9937]     # Hamburg
        ],
        "Miami": [
            [-22.9068, -43.1729], # Rio de Janeiro
            [-15.0, -45.0],       # Brazilian coast
            [-5.0, -50.0],        # South Atlantic
            [5.0, -55.0],         # Equatorial Atlantic
            [15.0, -60.0],        # Tropical Atlantic
            [20.0, -65.0],        # Caribbean Sea
            [22.0, -70.0],        # Bahamas approach
            [24.0, -76.0],        # Florida Straits
            [25.7617, -80.1918]   # Miami
        ]
    },
    "Hamburg": {
        "New York": [
            [53.5511, 9.9937],    # Hamburg
            [54.0, 7.0],          # North Sea
            [55.0, -5.0],         # English Channel
            [52.0, -20.0],        # Mid Atlantic
            [48.0, -35.0],        # Central Atlantic
            [45.0, -45.0],        # West Atlantic
            [42.0, -55.0],        # Approaches to North America
            [40.7128, -74.0060]   # New York
        ],
        "Rotterdam": [
            [53.5511, 9.9937],    # Hamburg
            [53.5, 7.5],          # German Bight
            [52.5, 5.0],          # North Sea
            [51.9225, 4.1437]     # Rotterdam
        ],
        "Lisbon": [
            [53.5511, 9.9937],    # Hamburg
            [53.0, 6.0],          # North Sea
            [51.0, -2.0],         # English Channel
            [47.0, -6.0],         # Bay of Biscay
            [42.0, -9.0],         # Portuguese coast
            [39.0, -10.0],        # Lisbon approach
            [38.7223, -9.1393]    # Lisbon
        ],
        "Rio de Janeiro": [
            [53.5511, 9.9937],    # Hamburg
            [52.0, 3.0],          # North Sea
            [48.0, -8.0],         # Bay of Biscay
            [40.0, -15.0],        # Off Portugal
            [30.0, -20.0],        # Central Atlantic
            [20.0, -30.0],        # Tropical Atlantic
            [10.0, -35.0],        # Equatorial Atlantic
            [0.0, -38.0],         # South Atlantic
            [-15.0, -40.0],       # Brazilian basin
            [-22.0, -42.0],       # Rio approach
            [-22.9068, -43.1729]  # Rio de Janeiro
        ],
        "Miami": [
            [53.5511, 9.9937],    # Hamburg
            [52.0, 3.0],          # North Sea
            [48.0, -8.0],         # Bay of Biscay
            [40.0, -20.0],        # Central Atlantic
            [30.0, -35.0],        # West Atlantic
            [25.0, -50.0],        # Caribbean approach
            [23.0, -70.0],        # Bahamas
            [25.0, -78.0],        # Florida Straits
            [25.7617, -80.1918]   # Miami
        ]
    },
    "Miami": {
        "New York": [
            [25.7617, -80.1918],  # Miami
            [27.0, -79.0],        # Florida coast
            [30.0, -78.0],        # Off Cape Hatteras
            [35.0, -75.0],        # US East Coast
            [38.0, -74.0],        # New York approach
            [40.7128, -74.0060]   # New York
        ],
        "Rotterdam": [
            [25.7617, -80.1918],  # Miami
            [27.0, -78.0],        # Bahamas
            [30.0, -70.0],        # West Atlantic
            [35.0, -55.0],        # Central Atlantic
            [40.0, -40.0],        # Mid Atlantic
            [45.0, -25.0],        # East Atlantic
            [48.0, -15.0],        # Approaches to Europe
            [50.0, -5.0],         # English Channel
            [51.0, 2.0],          # North Sea
            [51.9225, 4.1437]     # Rotterdam
        ],
        "Lisbon": [
            [25.7617, -80.1918],  # Miami
            [27.0, -78.0],        # Bahamas
            [30.0, -65.0],        # West Atlantic
            [35.0, -50.0],        # Central Atlantic
            [37.0, -35.0],        # East Atlantic
            [36.0, -20.0],        # Approaches to Iberia
            [37.5, -12.0],        # Portuguese coast
            [38.7223, -9.1393]    # Lisbon
        ],
        "Rio de Janeiro": [
            [25.7617, -80.1918],  # Miami
            [23.0, -78.0],        # Bahamas
            [20.0, -70.0],        # Caribbean Sea
            [15.0, -60.0],        # South of Caribbean
            [10.0, -55.0],        # Equatorial Atlantic
            [0.0, -50.0],         # South Atlantic
            [-10.0, -45.0],       # Brazilian basin
            [-20.0, -43.0],       # Brazilian coast
            [-22.9068, -43.1729]  # Rio de Janeiro
        ],
        "Hamburg": [
            [25.7617, -80.1918],  # Miami
            [27.0, -78.0],        # Bahamas
            [30.0, -70.0],        # West Atlantic
            [35.0, -55.0],        # Central Atlantic
            [40.0, -40.0],        # Mid Atlantic
            [45.0, -25.0],        # East Atlantic
            [48.0, -15.0],        # Approaches to Europe
            [50.0, -5.0],         # English Channel
            [52.0, 3.0],          # North Sea
            [53.5, 7.0],          # German Bight
            [53.8, 8.5],          # Elbe approach
            [53.5511, 9.9937]     # Hamburg
        ]

    }
}
import csv

# Add the shipping route as a PolyLine

path =[]
with open("output.csv", newline="") as csvfile:
    reader = csv.reader(csvfile)
    header = next(reader)  # Skip the header row
    for row in reader:
        path.append(row[0])

path = path[0].split("-")


for i in range(len(path)-1):
    folium.PolyLine(locations=routes[path[i]][path[i+1]], color="blue", weight=5, opacity=1).add_to(world_map)
    # print("Distance between {a} and {b} is about {c} nautical miles.".format(a = path[i], b = path[i+1], c = round(hvsin.routeSum(routes[path[i]][path[i+1]]), 2)))
    c = "Distance between {a} and {b} is about {c} nautical miles.".format(a = path[i], b = path[i+1], c = round(hvsin.routeSum(routes[path[i]][path[i+1]]), 2))
    folium.Marker(
        location = routes[path[i]][path[i+1]][2],
        popup = folium.Popup(c, max_width = 300),
        tooltip = "Distance",
        icon = folium.Icon(color="red", icon="info-sign")
    ).add_to(world_map)
    


for port in ports:
    folium.Marker(
        location = [port["lat"], port["lon"]],
        popup = folium.Popup(port["info"],max_width = 300),
        tooltip = port["name"]
    ).add_to(world_map)


    folium.Element(bigger_style).add_to(world_map)
    
    world_map.save("world_map_with_ports.html")



# Open the generated HTML file in the default web browser
import webbrowser
import os

# Specify the path to your HTML file
file_path = 'world_map_with_ports.html' 


# Convert the file path to an absolute path for reliability
abs_file_path = os.path.abspath(file_path)

# Construct the file URL
url = 'file://' + abs_file_path

# Open the URL in a new browser tab
webbrowser.open_new_tab(url) 
