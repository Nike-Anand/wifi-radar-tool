#ifndef webfiles_h
#define webfiles_h

#include "Arduino.h"

// Dummy variables for compatibility with original web interface
const char scanhtml[] PROGMEM = "<html><body><h1>Scan not available in simple mode</h1></body></html>";
const char infohtml[] PROGMEM = "<html><body><h1>Info not available in simple mode</h1></body></html>";
const char ssidshtml[] PROGMEM = "<html><body><h1>SSIDs not available in simple mode</h1></body></html>";
const char attackhtml[] PROGMEM = "<html><body><h1>Attack not available in simple mode</h1></body></html>";
const char settingshtml[] PROGMEM = "<html><body><h1>Settings not available in simple mode</h1></body></html>";
const char stylecss[] PROGMEM = "body{color:white;}";
const char ssidsjs[] PROGMEM = "console.log('Simple mode');";
const char sitejs[] PROGMEM = "console.log('Simple mode');";
const char attackjs[] PROGMEM = "console.log('Simple mode');";
const char scanjs[] PROGMEM = "console.log('Simple mode');";
const char settingsjs[] PROGMEM = "console.log('Simple mode');";

// Language files (minimal)
const char hulang[] PROGMEM = "{}";
const char jalang[] PROGMEM = "{}";
const char nllang[] PROGMEM = "{}";
const char filang[] PROGMEM = "{}";
const char cnlang[] PROGMEM = "{}";
const char rulang[] PROGMEM = "{}";
const char pllang[] PROGMEM = "{}";
const char uklang[] PROGMEM = "{}";
const char delang[] PROGMEM = "{}";
const char itlang[] PROGMEM = "{}";
const char enlang[] PROGMEM = "{}";
const char frlang[] PROGMEM = "{}";
const char inlang[] PROGMEM = "{}";
const char kolang[] PROGMEM = "{}";
const char rolang[] PROGMEM = "{}";
const char dalang[] PROGMEM = "{}";
const char ptbrlang[] PROGMEM = "{}";
const char cslang[] PROGMEM = "{}";
const char tlhlang[] PROGMEM = "{}";
const char eslang[] PROGMEM = "{}";
const char thlang[] PROGMEM = "{}";

const char index_html[] PROGMEM = R"=====(
<!DOCTYPE html>
<html>
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>ESP8266 Deauther - Simple Interface</title>
    <style>
        * { margin: 0; padding: 0; box-sizing: border-box; }
        body { font-family: Arial, sans-serif; background: #1a1a1a; color: #fff; padding: 20px; }
        .container { max-width: 800px; margin: 0 auto; }
        h1 { text-align: center; color: #ff6b6b; margin-bottom: 30px; }
        .warning { background: #ff4444; padding: 15px; border-radius: 5px; margin-bottom: 20px; text-align: center; }
        .section { background: #2d2d2d; padding: 20px; margin-bottom: 20px; border-radius: 10px; }
        .section h2 { color: #4ecdc4; margin-bottom: 15px; }
        .button-grid { display: grid; grid-template-columns: repeat(auto-fit, minmax(200px, 1fr)); gap: 15px; }
        .btn { padding: 15px 20px; border: none; border-radius: 5px; cursor: pointer; font-size: 16px; transition: all 0.3s; }
        .btn-primary { background: #4ecdc4; color: #000; }
        .btn-danger { background: #ff6b6b; color: #fff; }
        .btn-warning { background: #ffa726; color: #000; }
        .btn-success { background: #66bb6a; color: #000; }
        .btn:hover { transform: translateY(-2px); box-shadow: 0 4px 8px rgba(0,0,0,0.3); }
        .status { display: inline-block; padding: 5px 10px; border-radius: 3px; font-size: 12px; margin-left: 10px; }
        .status.active { background: #66bb6a; color: #000; }
        .status.inactive { background: #666; color: #fff; }
        .console { background: #000; padding: 15px; border-radius: 5px; height: 200px; overflow-y: auto; font-family: monospace; font-size: 12px; }
        .flex { display: flex; gap: 10px; align-items: center; flex-wrap: wrap; }
        .network-btn { padding: 10px 15px; margin: 5px; background: #333; color: #fff; border: 1px solid #555; border-radius: 5px; cursor: pointer; transition: all 0.3s; }
        .network-btn:hover { background: #ff6b6b; border-color: #ff6b6b; }
        .network-info { font-size: 12px; color: #aaa; margin-left: 10px; }
    </style>
</head>
<body>
    <div class="container">
        <h1>ESP8266 Deauther - Simple Interface</h1>
        
        <div class="warning">
            WARNING: Only use on networks you own or have explicit permission to test. Educational purposes only!
        </div>

        <div class="section">
            <h2>Network Scanning</h2>
            <div class="flex">
                <button class="btn btn-primary" onclick="scanAPs()">Scan Networks</button>
                <button class="btn btn-success" onclick="stopAll()">Stop All Attacks</button>
            </div>
        </div>

        <div class="section">
            <h2>Available Networks</h2>
            <div id="networkList">Click 'Scan Networks' to find WiFi networks</div>
        </div>

        <div class="section">
            <h2>Attack Status</h2>
            <div class="button-grid">
                <button class="btn btn-warning" onclick="quickBeacon()">Beacon Spam</button>
                <button class="btn btn-primary" onclick="showStatus()">Show Status</button>
            </div>
            <div style="margin-top: 15px;">
                Deauth Attack: <span class="status inactive" id="deauthStatus">INACTIVE</span>
                Beacon Spam: <span class="status inactive" id="beaconStatus">INACTIVE</span>
            </div>
        </div>

        <div class="section">
            <h2>Console Output</h2>
            <div class="console" id="console"></div>
            <button class="btn btn-primary" onclick="clearConsole()" style="margin-top: 10px;">Clear Console</button>
        </div>
    </div>

    <script>
        let deauthActive = false;
        let beaconActive = false;

        async function sendCmd(cmd) {
            try {
                const response = await fetch('/run', {
                    method: 'POST',
                    headers: { 'Content-Type': 'application/x-www-form-urlencoded' },
                    body: 'cmd=' + encodeURIComponent(cmd)
                });
                const result = await response.text();
                log('> ' + cmd);
                if (result.trim()) log(result);
                return result;
            } catch (error) {
                log('Error: ' + error.message);
                return '';
            }
        }

        function log(message) {
            const console = document.getElementById('console');
            const time = new Date().toLocaleTimeString();
            console.innerHTML += '[' + time + '] ' + message + '\n';
            console.scrollTop = console.scrollHeight;
        }

        function clearConsole() {
            document.getElementById('console').innerHTML = '';
        }

        async function scanAPs() {
            log('Scanning for networks...');
            await sendCmd('scan aps');
            log('Waiting 5 seconds for scan to complete...');
            setTimeout(loadNetworks, 5000);
        }

        async function loadNetworks() {
            try {
                const response = await fetch('/scan.json');
                const data = await response.json();
                log('Found ' + data.aps.length + ' networks');
                displayNetworks(data.aps);
            } catch (error) {
                log('Error loading networks: ' + error.message);
                document.getElementById('networkList').innerHTML = 'Error loading networks. Try scanning again.';
            }
        }

        function displayNetworks(networks) {
            const networkList = document.getElementById('networkList');
            
            if (!networks || networks.length === 0) {
                networkList.innerHTML = 'No networks found. Try scanning again.';
                return;
            }
            
            let html = '';
            for (let i = 0; i < networks.length; i++) {
                const network = networks[i];
                const ssid = network.ssid || ('Hidden_' + network.id);
                const channel = network.ch || '?';
                const rssi = network.rssi || '?';
                
                html += '<button class="network-btn" onclick="attackNetwork(' + network.id + ', \'' + ssid.replace(/'/g, '\\\'') + '\')">'
                     + ssid + '<span class="network-info">CH:' + channel + ' (' + rssi + 'dBm)</span></button>';
            }
            
            networkList.innerHTML = html;
            window.currentNetworks = networks;
        }

        async function attackNetwork(index, ssid) {
            log('Targeting: ' + ssid);
            await sendCmd('stop');
            const selectResult = await sendCmd('select ap ' + index);
            if (selectResult.includes('ERROR') || selectResult.includes('not found')) {
                log('Failed to select network. Try scanning again.');
                return;
            }
            const attackResult = await sendCmd('attack -d');
            if (attackResult.includes('ERROR')) {
                log('Attack failed to start');
                return;
            }
            deauthActive = true;
            updateStatus('deauth', true);
            log('Deauth attack started on: ' + ssid);
        }

        async function quickBeacon() {
            log('Setting up beacon spam...');
            await sendCmd('add ssid "Free WiFi"');
            await sendCmd('add ssid "Hotel WiFi"');
            await sendCmd('add ssid "Guest Network"');
            await sendCmd('attack -b');
            beaconActive = true;
            updateStatus('beacon', true);
            log('Beacon spam started');
        }

        async function stopAll() {
            await sendCmd('stop');
            deauthActive = false;
            beaconActive = false;
            updateStatus('deauth', false);
            updateStatus('beacon', false);
            log('All attacks stopped');
        }

        async function showStatus() {
            try {
                const response = await fetch('/attack.json');
                const data = await response.json();
                updateAttackStatus(data);
            } catch (error) {
                await sendCmd('show');
            }
        }

        function updateAttackStatus(data) {
            if (data.deauth && data.deauth.running) {
                deauthActive = true;
                updateStatus('deauth', true);
            } else {
                deauthActive = false;
                updateStatus('deauth', false);
            }
            
            if (data.beacon && data.beacon.running) {
                beaconActive = true;
                updateStatus('beacon', true);
            } else {
                beaconActive = false;
                updateStatus('beacon', false);
            }
        }

        function updateStatus(type, active) {
            const element = document.getElementById(type + 'Status');
            if (active) {
                element.textContent = 'ACTIVE';
                element.className = 'status active';
            } else {
                element.textContent = 'INACTIVE';
                element.className = 'status inactive';
            }
        }

        setInterval(showStatus, 2000);

        log('WiFi Deauther Ready');
        log('1. Click "Scan Networks" to find WiFi');
        log('2. Click any network name to attack it');
    </script>
</body>
</html>
)=====";

#endif