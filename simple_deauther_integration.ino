/*
 * Simple ESP8266 Deauther Web Interface Integration
 * This file shows how to integrate the simple web interface with the existing deauther code
 */

// Add this to your webfiles.h or create a new web handler

const char simple_deauther_html[] PROGMEM = R"=====(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Simple ESP8266 Deauther</title>
    <style>
        * { margin: 0; padding: 0; box-sizing: border-box; }
        body {
            font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            min-height: 100vh;
            padding: 20px;
        }
        .container {
            max-width: 1200px;
            margin: 0 auto;
            background: white;
            border-radius: 15px;
            box-shadow: 0 20px 40px rgba(0,0,0,0.1);
            overflow: hidden;
        }
        .header {
            background: linear-gradient(135deg, #36393e 0%, #2c2f33 100%);
            color: white;
            padding: 30px;
            text-align: center;
        }
        .header h1 { font-size: 2.5em; margin-bottom: 10px; }
        .status {
            padding: 10px;
            text-align: center;
            font-weight: bold;
            transition: all 0.3s ease;
        }
        .status.connected { background: #4CAF50; color: white; }
        .status.loading { background: #FF9800; color: white; }
        .status.error { background: #f44336; color: white; }
        .main-content { padding: 30px; }
        .section {
            margin-bottom: 40px;
            padding: 25px;
            border: 2px solid #e0e0e0;
            border-radius: 10px;
            background: #fafafa;
        }
        .section h2 {
            color: #333;
            margin-bottom: 20px;
            font-size: 1.5em;
            border-bottom: 2px solid #667eea;
            padding-bottom: 10px;
        }
        .button-grid {
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(200px, 1fr));
            gap: 15px;
            margin-bottom: 20px;
        }
        .btn {
            padding: 15px 25px;
            border: none;
            border-radius: 8px;
            font-size: 16px;
            font-weight: bold;
            cursor: pointer;
            transition: all 0.3s ease;
            text-transform: uppercase;
            letter-spacing: 1px;
        }
        .btn:hover {
            transform: translateY(-2px);
            box-shadow: 0 5px 15px rgba(0,0,0,0.2);
        }
        .btn-primary { background: #667eea; color: white; }
        .btn-success { background: #4CAF50; color: white; }
        .btn-danger { background: #f44336; color: white; }
        .btn-warning { background: #FF9800; color: white; }
        .btn-info { background: #2196F3; color: white; }
        .input-group {
            display: flex;
            gap: 10px;
            margin-bottom: 15px;
            align-items: center;
        }
        .input-group label {
            min-width: 120px;
            font-weight: bold;
        }
        .input-group input, .input-group select {
            flex: 1;
            padding: 10px;
            border: 2px solid #ddd;
            border-radius: 5px;
            font-size: 14px;
        }
        .results {
            background: #f5f5f5;
            border: 1px solid #ddd;
            border-radius: 5px;
            padding: 15px;
            margin-top: 15px;
            max-height: 300px;
            overflow-y: auto;
            font-family: monospace;
            white-space: pre-wrap;
        }
        .attack-controls {
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(250px, 1fr));
            gap: 20px;
        }
        .attack-card {
            background: white;
            border: 2px solid #e0e0e0;
            border-radius: 10px;
            padding: 20px;
            text-align: center;
        }
        .attack-card h3 {
            margin-bottom: 15px;
            color: #333;
        }
        .attack-status {
            padding: 8px 15px;
            border-radius: 20px;
            font-size: 12px;
            font-weight: bold;
            margin-bottom: 15px;
            display: inline-block;
        }
        .status-inactive { background: #e0e0e0; color: #666; }
        .status-active { background: #4CAF50; color: white; }
        .warning {
            background: #fff3cd;
            border: 1px solid #ffeaa7;
            color: #856404;
            padding: 15px;
            border-radius: 5px;
            margin-bottom: 20px;
        }
        .info {
            background: #d1ecf1;
            border: 1px solid #bee5eb;
            color: #0c5460;
            padding: 15px;
            border-radius: 5px;
            margin-bottom: 20px;
        }
    </style>
</head>
<body>
    <div class="container">
        <div class="header">
            <h1>🛡️ Simple ESP8266 Deauther</h1>
            <p>Easy-to-use WiFi Security Testing Tool</p>
        </div>
        <div id="status" class="status loading">Connecting...</div>
        <div class="main-content">
            <div class="warning">
                <strong>⚠️ Legal Warning:</strong> This tool is for educational and authorized testing purposes only. 
                Use only on networks you own or have explicit permission to test.
            </div>
            
            <!-- Quick Actions -->
            <div class="section">
                <h2>🚀 Quick Actions</h2>
                <div class="button-grid">
                    <button class="btn btn-primary" onclick="quickScan()">🔍 Quick Scan</button>
                    <button class="btn btn-danger" onclick="quickDeauth()">⚔️ Quick Deauth</button>
                    <button class="btn btn-warning" onclick="quickBeacon()">📡 Spam Networks</button>
                    <button class="btn btn-info" onclick="showStatus()">📊 Show Status</button>
                </div>
            </div>

            <!-- Scan Section -->
            <div class="section">
                <h2>📡 Network Scanning</h2>
                <div class="input-group">
                    <label>Channel:</label>
                    <select id="scanChannel">
                        <option value="all">All Channels</option>
                        <option value="1">Channel 1</option>
                        <option value="6">Channel 6</option>
                        <option value="11">Channel 11</option>
                    </select>
                </div>
                <div class="button-grid">
                    <button class="btn btn-primary" onclick="scanAPs()">🔍 Scan Access Points</button>
                    <button class="btn btn-info" onclick="scanStations()">📱 Scan Devices</button>
                    <button class="btn btn-success" onclick="selectAllTargets()">✅ Select All</button>
                </div>
            </div>

            <!-- Attack Section -->
            <div class="section">
                <h2>⚔️ Attack Controls</h2>
                <div class="attack-controls">
                    <div class="attack-card">
                        <h3>Deauth Attack</h3>
                        <div id="deauthStatus" class="attack-status status-inactive">INACTIVE</div>
                        <button class="btn btn-danger" onclick="toggleDeauth()">Start Deauth</button>
                    </div>
                    <div class="attack-card">
                        <h3>Beacon Spam</h3>
                        <div id="beaconStatus" class="attack-status status-inactive">INACTIVE</div>
                        <button class="btn btn-warning" onclick="toggleBeacon()">Start Beacon</button>
                    </div>
                </div>
                <div class="button-grid" style="margin-top: 20px;">
                    <button class="btn btn-danger" onclick="stopAll()">🛑 Stop All</button>
                </div>
            </div>

            <!-- Console -->
            <div class="section">
                <h2>📟 Console</h2>
                <div id="console" class="results">Ready...</div>
                <button class="btn btn-warning" onclick="clearConsole()">🧹 Clear</button>
            </div>
        </div>
    </div>

    <script>
        let attackStates = { deauth: false, beacon: false };

        function log(msg) {
            const console = document.getElementById('console');
            const time = new Date().toLocaleTimeString();
            console.textContent += `[${time}] ${msg}\n`;
            console.scrollTop = console.scrollHeight;
        }

        function clearConsole() {
            document.getElementById('console').textContent = 'Console cleared...\n';
        }

        function updateStatus(msg, type = 'connected') {
            document.getElementById('status').textContent = msg;
            document.getElementById('status').className = `status ${type}`;
        }

        async function sendCmd(cmd) {
            try {
                updateStatus('Executing...', 'loading');
                log(`> ${cmd}`);
                const response = await fetch(`/run?cmd=${encodeURIComponent(cmd)}`);
                if (response.ok) {
                    updateStatus('Connected', 'connected');
                    log('✓ Command executed');
                    return true;
                } else {
                    throw new Error('Command failed');
                }
            } catch (error) {
                updateStatus('Error', 'error');
                log(`✗ Error: ${error.message}`);
                return false;
            }
        }

        // Quick Actions
        async function quickScan() {
            log('Starting quick scan...');
            await sendCmd('scan aps');
            setTimeout(async () => {
                await sendCmd('select aps');
                log('Quick scan complete - all APs selected');
            }, 3000);
        }

        async function quickDeauth() {
            if (attackStates.deauth) {
                await sendCmd('stop attack');
                attackStates.deauth = false;
                updateAttackUI();
                log('Deauth attack stopped');
            } else {
                await sendCmd('attack -d');
                attackStates.deauth = true;
                updateAttackUI();
                log('Deauth attack started');
            }
        }

        async function quickBeacon() {
            if (attackStates.beacon) {
                await sendCmd('stop attack');
                attackStates.beacon = false;
                updateAttackUI();
                log('Beacon spam stopped');
            } else {
                // Add some default SSIDs first
                await sendCmd('add ssid "Free WiFi"');
                await sendCmd('add ssid "FBI Surveillance Van"');
                await sendCmd('add ssid "Virus.exe"');
                await sendCmd('attack -b');
                attackStates.beacon = true;
                updateAttackUI();
                log('Beacon spam started with default SSIDs');
            }
        }

        async function showStatus() {
            await sendCmd('show selected');
            await sendCmd('attack status');
        }

        // Scan functions
        async function scanAPs() {
            const channel = document.getElementById('scanChannel').value;
            const cmd = channel === 'all' ? 'scan aps' : `scan aps -ch ${channel}`;
            await sendCmd(cmd);
            log('AP scan started - wait 3 seconds...');
        }

        async function scanStations() {
            const channel = document.getElementById('scanChannel').value;
            const cmd = channel === 'all' ? 'scan stations -t 15s' : `scan stations -t 15s -ch ${channel}`;
            await sendCmd(cmd);
            log('Station scan started - wait 15 seconds...');
        }

        async function selectAllTargets() {
            await sendCmd('select aps');
            await sendCmd('select stations');
            log('All targets selected');
        }

        // Attack functions
        async function toggleDeauth() {
            attackStates.deauth = !attackStates.deauth;
            if (attackStates.deauth) {
                await sendCmd('attack -d');
            } else {
                await sendCmd('stop attack');
            }
            updateAttackUI();
        }

        async function toggleBeacon() {
            attackStates.beacon = !attackStates.beacon;
            if (attackStates.beacon) {
                await sendCmd('attack -b');
            } else {
                await sendCmd('stop attack');
            }
            updateAttackUI();
        }

        async function stopAll() {
            await sendCmd('stop');
            attackStates.deauth = false;
            attackStates.beacon = false;
            updateAttackUI();
            log('All attacks stopped');
        }

        function updateAttackUI() {
            // Update deauth status
            const deauthEl = document.getElementById('deauthStatus');
            deauthEl.textContent = attackStates.deauth ? 'ACTIVE' : 'INACTIVE';
            deauthEl.className = `attack-status ${attackStates.deauth ? 'status-active' : 'status-inactive'}`;
            
            // Update beacon status
            const beaconEl = document.getElementById('beaconStatus');
            beaconEl.textContent = attackStates.beacon ? 'ACTIVE' : 'INACTIVE';
            beaconEl.className = `attack-status ${attackStates.beacon ? 'status-active' : 'status-inactive'}`;
        }

        // Initialize
        window.addEventListener('load', () => {
            updateStatus('Connected', 'connected');
            log('Simple Deauther Interface Ready');
            log('Use Quick Actions for common tasks');
            updateAttackUI();
        });
    </script>
</body>
</html>
)=====";

// Add this to your web server setup in the main .ino file:

void setupSimpleWebInterface() {
    // Add route for simple interface
    webServer.on("/simple", HTTP_GET, []() {
        webServer.send_P(200, "text/html", simple_deauther_html);
    });
    
    // The existing /run endpoint should already handle CLI commands
    // If not, add this:
    webServer.on("/run", HTTP_GET, []() {
        String cmd = webServer.arg("cmd");
        if (cmd.length() > 0) {
            // Execute CLI command
            cli.exec(cmd);
            webServer.send(200, "text/plain", "OK");
        } else {
            webServer.send(400, "text/plain", "No command specified");
        }
    });
}

// In your main setup() function, call:
// setupSimpleWebInterface();

// Access the simple interface at: http://[ESP_IP]/simple