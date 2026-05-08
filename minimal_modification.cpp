/*
 * Minimal Modification Example for ESP8266 Deauther
 * 
 * This shows the exact changes needed to add the simple web interface
 * to the existing ESP8266 Deauther project.
 */

// 1. ADD THIS TO webfiles.h (or create new file)
// Replace the existing complex web interface with this simple one

const char SIMPLE_HTML[] PROGMEM = R"=====(
<!DOCTYPE html>
<html>
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Simple Deauther</title>
    <style>
        body { font-family: Arial; background: #2c3e50; color: white; padding: 20px; }
        .container { max-width: 800px; margin: 0 auto; background: #34495e; padding: 20px; border-radius: 10px; }
        .btn { padding: 15px 30px; margin: 10px; border: none; border-radius: 5px; font-size: 16px; cursor: pointer; }
        .btn-scan { background: #3498db; color: white; }
        .btn-attack { background: #e74c3c; color: white; }
        .btn-stop { background: #95a5a6; color: white; }
        .btn-beacon { background: #f39c12; color: white; }
        .status { padding: 10px; margin: 10px 0; border-radius: 5px; }
        .status-ok { background: #27ae60; }
        .status-error { background: #e74c3c; }
        .console { background: #1a1a1a; color: #00ff00; padding: 15px; border-radius: 5px; height: 200px; overflow-y: auto; font-family: monospace; }
    </style>
</head>
<body>
    <div class="container">
        <h1>🛡️ Simple ESP8266 Deauther</h1>
        <div id="status" class="status status-ok">Ready</div>
        
        <h2>Quick Actions</h2>
        <button class="btn btn-scan" onclick="quickScan()">🔍 Quick Scan & Select</button>
        <button class="btn btn-attack" onclick="quickDeauth()">⚔️ Deauth Attack</button>
        <button class="btn btn-beacon" onclick="quickBeacon()">📡 Fake Networks</button>
        <button class="btn btn-stop" onclick="stopAll()">🛑 Stop All</button>
        
        <h2>Manual Controls</h2>
        <button class="btn btn-scan" onclick="scanAPs()">Scan APs</button>
        <button class="btn btn-scan" onclick="scanStations()">Scan Stations</button>
        <button class="btn btn-attack" onclick="selectAll()">Select All</button>
        
        <h2>Console</h2>
        <div id="console" class="console">Ready to execute commands...\n</div>
        <button class="btn btn-stop" onclick="clearConsole()">Clear Console</button>
    </div>

    <script>
        let isDeauthActive = false;
        let isBeaconActive = false;

        function log(msg) {
            const console = document.getElementById('console');
            const time = new Date().toLocaleTimeString();
            console.innerHTML += `[${time}] ${msg}\n`;
            console.scrollTop = console.scrollHeight;
        }

        function setStatus(msg, isError = false) {
            const status = document.getElementById('status');
            status.textContent = msg;
            status.className = `status ${isError ? 'status-error' : 'status-ok'}`;
        }

        async function sendCommand(cmd) {
            try {
                log(`> ${cmd}`);
                const response = await fetch(`/run?cmd=${encodeURIComponent(cmd)}`);
                if (response.ok) {
                    setStatus('Command executed successfully');
                    log('✓ Success');
                    return true;
                } else {
                    throw new Error('Command failed');
                }
            } catch (error) {
                setStatus(`Error: ${error.message}`, true);
                log(`✗ Error: ${error.message}`);
                return false;
            }
        }

        // Quick Actions
        async function quickScan() {
            log('Starting quick scan...');
            await sendCommand('scan aps');
            setTimeout(async () => {
                await sendCommand('select aps');
                log('Quick scan complete - all APs selected');
            }, 3000);
        }

        async function quickDeauth() {
            if (isDeauthActive) {
                await sendCommand('stop attack');
                isDeauthActive = false;
                log('Deauth attack stopped');
            } else {
                await sendCommand('attack -d');
                isDeauthActive = true;
                log('Deauth attack started');
            }
        }

        async function quickBeacon() {
            if (isBeaconActive) {
                await sendCommand('stop attack');
                isBeaconActive = false;
                log('Beacon spam stopped');
            } else {
                // Add default SSIDs
                await sendCommand('add ssid "Free WiFi"');
                await sendCommand('add ssid "FBI Van #3"');
                await sendCommand('add ssid "Virus.exe"');
                await sendCommand('attack -b');
                isBeaconActive = true;
                log('Beacon spam started');
            }
        }

        async function stopAll() {
            await sendCommand('stop');
            isDeauthActive = false;
            isBeaconActive = false;
            log('All attacks stopped');
        }

        // Manual Controls
        async function scanAPs() {
            await sendCommand('scan aps');
            log('AP scan started');
        }

        async function scanStations() {
            await sendCommand('scan stations -t 15s');
            log('Station scan started (15s)');
        }

        async function selectAll() {
            await sendCommand('select aps');
            await sendCommand('select stations');
            log('All targets selected');
        }

        function clearConsole() {
            document.getElementById('console').innerHTML = 'Console cleared...\n';
        }

        // Initialize
        window.addEventListener('load', () => {
            log('Simple Deauther Interface Ready');
            log('Click "Quick Scan & Select" to start');
        });
    </script>
</body>
</html>
)=====";

// 2. MODIFY YOUR MAIN .ino FILE
// Add this to your web server setup (usually in wifi.cpp or main .ino file)

void setupSimpleInterface() {
    // Replace the main index route with simple interface
    webServer.on("/", HTTP_GET, []() {
        webServer.send_P(200, "text/html", SIMPLE_HTML);
    });
    
    // Ensure the /run endpoint exists for command execution
    webServer.on("/run", HTTP_GET, []() {
        String cmd = webServer.arg("cmd");
        if (cmd.length() > 0) {
            // Execute the CLI command
            cli.exec(cmd);
            webServer.send(200, "text/plain", "OK");
        } else {
            webServer.send(400, "text/plain", "Missing cmd parameter");
        }
    });
}

// 3. CALL THE SETUP FUNCTION
// In your main setup() or wherever you initialize the web server:
// setupSimpleInterface();

// 4. OPTIONAL: Keep original interface accessible
// If you want to keep both interfaces:

void setupBothInterfaces() {
    // Simple interface as default
    webServer.on("/", HTTP_GET, []() {
        webServer.send_P(200, "text/html", SIMPLE_HTML);
    });
    
    // Original interface at /advanced
    webServer.on("/advanced", HTTP_GET, []() {
        // Send original complex interface
        webServer.send_P(200, "text/html", index_html);
    });
    
    // Command execution endpoint
    webServer.on("/run", HTTP_GET, []() {
        String cmd = webServer.arg("cmd");
        if (cmd.length() > 0) {
            cli.exec(cmd);
            webServer.send(200, "text/plain", "OK");
        } else {
            webServer.send(400, "text/plain", "Missing cmd parameter");
        }
    });
}

/*
 * SUMMARY OF CHANGES:
 * 
 * 1. Replace complex HTML/CSS/JS with simple interface
 * 2. Add web server routes for simple interface
 * 3. Ensure CLI command execution endpoint exists
 * 4. Upload and test
 * 
 * BENEFITS:
 * - Much simpler to use (click buttons instead of typing commands)
 * - Faster loading (less code)
 * - Mobile-friendly interface
 * - All main functions accessible with one click
 * - Real-time console output
 * 
 * USAGE:
 * 1. Connect to ESP8266 WiFi AP
 * 2. Navigate to 192.168.4.1 (or device IP)
 * 3. Click "Quick Scan & Select" to find targets
 * 4. Click "Deauth Attack" to start attacking
 * 5. Click "Stop All" to stop attacks
 * 
 * That's it! No more complex CLI commands needed.
 */