#ifndef webfiles_h
#define webfiles_h

#include "Arduino.h"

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
        .channel-select { padding: 10px; margin: 10px 5px; background: #444; color: #fff; border: none; border-radius: 5px; }
        .flex { display: flex; gap: 10px; align-items: center; flex-wrap: wrap; }
    </style>
</head>
<body>
    <div class="container">
        <h1>🛡️ ESP8266 Deauther - Simple Interface</h1>
        
        <div class="warning">
            ⚠️ WARNING: Only use on networks you own or have explicit permission to test. Educational purposes only!
        </div>

        <div class="section">
            <h2>🚀 Quick Actions</h2>
            <div class="button-grid">
                <button class="btn btn-primary" onclick="quickScan()">🔍 Quick Scan</button>
                <button class="btn btn-danger" onclick="quickDeauth()">⚔️ Quick Deauth</button>
                <button class="btn btn-warning" onclick="quickBeacon()">📡 Spam Networks</button>
                <button class="btn btn-success" onclick="stopAll()">🛑 Stop All</button>
            </div>
        </div>

        <div class="section">
            <h2>📡 Network Scanning</h2>
            <div class="flex">
                <select class="channel-select" id="channelSelect">
                    <option value="">All Channels</option>
                    <option value="1">Channel 1</option>
                    <option value="6">Channel 6</option>
                    <option value="11">Channel 11</option>
                </select>
                <button class="btn btn-primary" onclick="scanAPs()">Scan APs</button>
                <button class="btn btn-primary" onclick="scanStations()">Scan Devices</button>
                <button class="btn btn-success" onclick="selectAll()">Select All</button>
            </div>
        </div>

        <div class="section">
            <h2>⚔️ Attack Controls</h2>
            <div class="button-grid">
                <button class="btn btn-danger" onclick="toggleDeauth()">
                    Deauth Attack <span class="status inactive" id="deauthStatus">INACTIVE</span>
                </button>
                <button class="btn btn-warning" onclick="toggleBeacon()">
                    Beacon Spam <span class="status inactive" id="beaconStatus">INACTIVE</span>
                </button>
                <button class="btn btn-primary" onclick="showStatus()">📊 Show Status</button>
                <button class="btn btn-success" onclick="showTargets()">🎯 Show Targets</button>
            </div>
        </div>

        <div class="section">
            <h2>📟 Console Output</h2>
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
                log(`> ${cmd}`);
                if (result.trim()) log(result);
                return result;
            } catch (error) {
                log(`Error: ${error.message}`);
                return '';
            }
        }

        function log(message) {
            const console = document.getElementById('console');
            const time = new Date().toLocaleTimeString();
            console.innerHTML += `[${time}] ${message}\n`;
            console.scrollTop = console.scrollHeight;
        }

        function clearConsole() {
            document.getElementById('console').innerHTML = '';
        }

        async function quickScan() {
            log('Starting quick scan...');
            await sendCmd('scan aps');
            await new Promise(resolve => setTimeout(resolve, 3000));
            await sendCmd('select aps');
            log('Quick scan completed - all APs selected');
        }

        async function quickDeauth() {
            if (!deauthActive) {
                await sendCmd('attack -d');
                deauthActive = true;
                updateStatus('deauth', true);
                log('Quick deauth attack started');
            } else {
                await sendCmd('stop attack');
                deauthActive = false;
                updateStatus('deauth', false);
                log('Deauth attack stopped');
            }
        }

        async function quickBeacon() {
            log('Setting up beacon spam...');
            await sendCmd('add ssid "Free WiFi"');
            await sendCmd('add ssid "Hotel WiFi"');
            await sendCmd('add ssid "Guest Network"');
            await sendCmd('add ssid "Public WiFi"');
            await sendCmd('add ssid "WiFi Hotspot"');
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

        async function scanAPs() {
            const channel = document.getElementById('channelSelect').value;
            const cmd = channel ? `scan aps -ch ${channel}` : 'scan aps';
            await sendCmd(cmd);
            log('AP scan initiated');
        }

        async function scanStations() {
            await sendCmd('scan stations -t 15s');
            log('Station scan initiated (15s)');
        }

        async function selectAll() {
            await sendCmd('select aps');
            await sendCmd('select stations');
            log('All targets selected');
        }

        async function toggleDeauth() {
            if (!deauthActive) {
                await sendCmd('attack -d');
                deauthActive = true;
                updateStatus('deauth', true);
            } else {
                await sendCmd('stop attack');
                deauthActive = false;
                updateStatus('deauth', false);
            }
        }

        async function toggleBeacon() {
            if (!beaconActive) {
                await sendCmd('attack -b');
                beaconActive = true;
                updateStatus('beacon', true);
            } else {
                await sendCmd('stop attack');
                beaconActive = false;
                updateStatus('beacon', false);
            }
        }

        async function showStatus() {
            await sendCmd('show');
        }

        async function showTargets() {
            await sendCmd('show selected');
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

        // Initialize
        log('Simple Deauther Interface Ready');
        log('Click Quick Scan to start, then Quick Deauth to attack');
    </script>
</body>
</html>
)=====";

#endif