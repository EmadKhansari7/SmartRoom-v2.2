#ifndef WEB_INTERFACE_H
#define WEB_INTERFACE_H

#include <ESP8266WebServer.h>
#include "system_states.h"

ESP8266WebServer server(80);

const char* webPage = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0, user-scalable=yes">
    <title>SmartRoom v2.2 | Industrial Control</title>
    <script src="https://cdn.tailwindcss.com"></script>
    <style>
        @import url('https://fonts.googleapis.com/css2?family=Inter:wght@400;500;600;700&display=swap');
        * { font-family: 'Inter', sans-serif; }
        
        @keyframes pulse {
            0%, 100% { opacity: 1; }
            50% { opacity: 0.5; }
        }
        .pulse-fast { animation: pulse 0.8s ease-in-out infinite; }
        
        .card-hover { transition: transform 0.2s, box-shadow 0.2s; }
        .card-hover:hover { transform: translateY(-4px); box-shadow: 0 20px 25px -12px rgba(0,0,0,0.2); }
        .btn-press:active { transform: scale(0.96); }
        
        .led-green { box-shadow: 0 0 10px #10b981; background-color: #10b981 !important; }
        .led-red { box-shadow: 0 0 10px #ef4444; background-color: #ef4444 !important; }
        .led-blue { box-shadow: 0 0 10px #3b82f6; background-color: #3b82f6 !important; }
        .led-purple { box-shadow: 0 0 10px #8b5cf6; background-color: #8b5cf6 !important; }
        .led-yellow { box-shadow: 0 0 10px #eab308; background-color: #eab308 !important; }
        
        ::-webkit-scrollbar { width: 6px; }
        ::-webkit-scrollbar-track { background: #1e1f2c; border-radius: 10px; }
        ::-webkit-scrollbar-thumb { background: #4f46e5; border-radius: 10px; }
    </style>
</head>
<body class="bg-gradient-to-br from-gray-100 to-gray-200 dark:from-gray-900 dark:to-gray-800 transition-all duration-300">
    <div class="container mx-auto px-4 py-6 max-w-4xl">
        <div class="flex justify-between items-center mb-6">
            <div>
                <h1 class="text-3xl font-bold bg-gradient-to-r from-blue-600 to-purple-600 bg-clip-text text-transparent">SmartRoom v2.2</h1>
                <p class="text-sm text-gray-500 dark:text-gray-400">Industrial Dual-MCU Control System</p>
            </div>
            <button onclick="toggleTheme()" class="bg-white dark:bg-gray-800 shadow-lg p-3 rounded-full hover:scale-110 transition">
                <span class="text-xl" id="themeIcon">🌙</span>
            </button>
        </div>
        
        <div class="bg-gradient-to-br from-blue-600 via-purple-600 to-pink-500 rounded-3xl p-6 mb-6 text-white shadow-2xl">
            <div class="flex justify-between items-start">
                <div>
                    <p class="opacity-80 text-sm font-medium">CURRENT TEMPERATURE</p>
                    <p class="text-7xl font-bold tracking-tighter" id="tempDisplay">--.-</p>
                    <p class="text-sm opacity-80">Celsius</p>
                </div>
                <div class="text-right">
                    <p class="text-sm opacity-80">Target</p>
                    <p class="text-3xl font-bold" id="targetDisplay">24</p>
                    <input type="range" id="targetSlider" min="15" max="40" step="0.5" 
                           class="w-36 mt-2 h-1 rounded-lg appearance-none bg-white/30" 
                           style="accent-color: white;" oninput="updateTargetLabel(this.value)">
                </div>
            </div>
            <div class="mt-6">
                <div class="h-3 bg-white/20 rounded-full overflow-hidden">
                    <div id="tempBar" class="h-full transition-all duration-500 rounded-full" style="width: 0%; background: linear-gradient(90deg, #fbbf24, #ef4444);"></div>
                </div>
                <div class="flex justify-between text-xs opacity-70 mt-1">
                    <span>COLD</span>
                    <span>NORMAL</span>
                    <span>HOT</span>
                </div>
            </div>
        </div>
        
        <div class="grid grid-cols-2 md:grid-cols-4 gap-4 mb-6">
            <div class="bg-white dark:bg-gray-800 rounded-2xl p-4 shadow-lg card-hover">
                <div class="flex items-center justify-between mb-2">
                    <span class="text-3xl">💡</span>
                    <span id="lampLed" class="w-3 h-3 rounded-full bg-gray-400"></span>
                </div>
                <p class="text-xs text-gray-500 uppercase tracking-wide">Lamp</p>
                <p id="lampStatus" class="text-xl font-bold">OFF</p>
            </div>
            <div class="bg-white dark:bg-gray-800 rounded-2xl p-4 shadow-lg card-hover">
                <div class="flex items-center justify-between mb-2">
                    <span class="text-3xl">❄️</span>
                    <span id="coolerLed" class="w-3 h-3 rounded-full bg-gray-400"></span>
                </div>
                <p class="text-xs text-gray-500 uppercase tracking-wide">Cooler</p>
                <p id="coolerStatus" class="text-xl font-bold">OFF</p>
            </div>
            <div class="bg-white dark:bg-gray-800 rounded-2xl p-4 shadow-lg card-hover">
                <div class="flex items-center justify-between mb-2">
                    <span class="text-3xl">🎛️</span>
                    <span id="pidLed" class="w-3 h-3 rounded-full bg-gray-400"></span>
                </div>
                <p class="text-xs text-gray-500 uppercase tracking-wide">PID Mode</p>
                <p id="pidStatus" class="text-xl font-bold">OFF</p>
            </div>
            <div class="bg-white dark:bg-gray-800 rounded-2xl p-4 shadow-lg card-hover">
                <div class="flex items-center justify-between mb-2">
                    <span class="text-3xl">⏱️</span>
                    <span id="timerLed" class="w-3 h-3 rounded-full bg-gray-400"></span>
                </div>
                <p class="text-xs text-gray-500 uppercase tracking-wide">Timer</p>
                <p id="timerStatus" class="text-xl font-bold">IDLE</p>
            </div>
        </div>
        
        <div class="bg-white/80 dark:bg-gray-800/80 backdrop-blur-sm rounded-2xl p-6 shadow-xl mb-6">
            <h3 class="font-bold text-lg mb-4 text-gray-700 dark:text-white">Control Panel</h3>
            <div class="grid grid-cols-2 md:grid-cols-4 gap-3">
                <button onclick="sendCmd('lamp')" class="bg-gradient-to-r from-blue-500 to-blue-600 hover:from-blue-600 hover:to-blue-700 text-white font-bold py-3 px-4 rounded-xl btn-press transition shadow-md">
                    Lamp
                </button>
                <button onclick="sendCmd('cooler')" class="bg-gradient-to-r from-cyan-500 to-cyan-600 hover:from-cyan-600 hover:to-cyan-700 text-white font-bold py-3 px-4 rounded-xl btn-press transition shadow-md">
                    Cooler                </button>
                <button onclick="sendCmd('pid')" class="bg-gradient-to-r from-purple-500 to-purple-600 hover:from-purple-600 hover:to-purple-700 text-white font-bold py-3 px-4 rounded-xl btn-press transition shadow-md">
                    PID
                </button>
                <button onclick="openTimerModal()" class="bg-gradient-to-r from-green-500 to-green-600 hover:from-green-600 hover:to-green-700 text-white font-bold py-3 px-4 rounded-xl btn-press transition shadow-md">
                    Timer
                </button>
                <button onclick="sendCmd('timer_cancel')" class="bg-gradient-to-r from-orange-500 to-orange-600 hover:from-orange-600 hover:to-orange-700 text-white font-bold py-3 px-4 rounded-xl btn-press transition shadow-md">
                    Cancel Timer
                </button>
                <button onclick="sendCmd('emergency')" class="bg-gradient-to-r from-red-500 to-red-600 hover:from-red-600 hover:to-red-700 text-white font-bold py-3 px-4 rounded-xl btn-press transition shadow-md col-span-2">
                    EMERGENCY STOP
                </button>
            </div>
        </div>
        
        <div class="grid grid-cols-1 md:grid-cols-2 gap-4 mb-6">
            <div class="bg-white/80 dark:bg-gray-800/80 backdrop-blur-sm rounded-2xl p-5 shadow-lg">
                <p class="text-sm text-gray-500 dark:text-gray-400 font-semibold mb-2">Fan Speed</p>
                <div class="flex gap-3">
                    <button onclick="setFanSpeed(0)" class="flex-1 py-3 rounded-xl bg-gray-300 dark:bg-gray-700 hover:bg-gray-400 transition font-bold">Off</button>
                    <button onclick="setFanSpeed(1)" class="flex-1 py-3 rounded-xl bg-blue-500 hover:bg-blue-600 text-white transition font-bold">Low</button>
                    <button onclick="setFanSpeed(2)" class="flex-1 py-3 rounded-xl bg-red-500 hover:bg-red-600 text-white transition font-bold">High</button>
                </div>
                <p id="fanSpeedText" class="text-xs text-center mt-3 text-gray-500">Current: Low</p>
            </div>
            <div class="bg-white/80 dark:bg-gray-800/80 backdrop-blur-sm rounded-2xl p-5 shadow-lg">
                <p class="text-sm text-gray-500 dark:text-gray-400 font-semibold mb-2">System Status</p>
                <div class="flex items-center justify-between">
                    <div class="flex items-center gap-2">
                        <span id="wifiIcon" class="text-2xl">📶</span>
                        <span id="wifiStrength" class="text-sm font-mono">-- dBm</span>
                    </div>
                    <div id="emergencyBadge" class="hidden">
                        <span class="bg-red-500 text-white px-3 py-1 rounded-full text-xs font-bold animate-pulse">EMERGENCY</span>
                    </div>
                </div>
            </div>
        </div>
        
        <div class="bg-white/80 dark:bg-gray-800/80 backdrop-blur-sm rounded-2xl p-5 shadow-lg">
            <h3 class="font-bold text-sm mb-3 text-gray-500 dark:text-gray-400">Event Log</h3>
            <div id="eventLog" class="text-xs space-y-2 font-mono max-h-32 overflow-y-auto">
                <div class="text-gray-400">System ready...</div>
            </div>
        </div>
    </div>
    
    <div id="timerModal" class="fixed inset-0 bg-black/60 hidden items-center justify-center z-50 backdrop-blur-sm">
        <div class="bg-white dark:bg-gray-800 rounded-2xl p-6 w-96 shadow-2xl transform transition-all">
            <h3 class="text-2xl font-bold mb-4 text-center">Set Timer</h3>
            <p class="text-center text-gray-500 text-sm mb-4">Enter duration in minutes</p>
            <input type="number" id="timerMinutes" min="1" max="720" value="60" 
                   class="w-full p-4 text-center text-2xl font-bold border-2 border-gray-300 dark:border-gray-600 rounded-xl mb-4 bg-transparent">
            <div class="flex gap-3">
                <button onclick="startTimerFromModal()" class="flex-1 bg-gradient-to-r from-green-500 to-green-600 text-white py-3 rounded-xl font-bold hover:scale-105 transition">
                    Start
                </button>
                <button onclick="closeTimerModal()" class="flex-1 bg-gray-500 text-white py-3 rounded-xl font-bold hover:bg-gray-600 transition">
                    Cancel
                </button>
            </div>
        </div>
    </div>
    
    <script>
        let darkMode = localStorage.getItem('darkMode') === 'true';
        
        function toggleTheme() {
            darkMode = !darkMode;
            localStorage.setItem('darkMode', darkMode);
            if (darkMode) {
                document.body.classList.add('dark');
                document.getElementById('themeIcon').innerHTML = '☀️';
            } else {
                document.body.classList.remove('dark');
                document.getElementById('themeIcon').innerHTML = '🌙';
            }
        }
        
        if (darkMode) {
            document.body.classList.add('dark');
            document.getElementById('themeIcon').innerHTML = '☀️';
        } else {
            document.getElementById('themeIcon').innerHTML = '🌙';
        }
        
        function updateTargetLabel(val) {
            document.getElementById('targetDisplay').innerText = val;
            setTargetTemp(val);
        }
        
        async function fetchStatus() {
            try {
                const res = await fetch('/status');
                const data = await res.json();
                
                document.getElementById('tempDisplay').innerText = data.temp.toFixed(1);
                document.getElementById('targetDisplay').innerText = data.targetTemp;
                document.getElementById('targetSlider').value = data.targetTemp;
                
                const percent = ((data.temp - 15) / 25) * 100;
                let barColor = '';
                if (data.temp < 20) barColor = 'linear-gradient(90deg, #3b82f6, #06b6d4)';
                else if (data.temp < 28) barColor = 'linear-gradient(90deg, #10b981, #84cc16)';
                else barColor = 'linear-gradient(90deg, #f59e0b, #ef4444)';
                document.getElementById('tempBar').style.background = barColor;
                document.getElementById('tempBar').style.width = Math.min(100, Math.max(0, percent)) + '%';
                
                document.getElementById('lampStatus').innerHTML = data.lamp ? '<span class="text-green-500">● ON</span>' : '<span class="text-red-500">○ OFF</span>';
                document.getElementById('coolerStatus').innerHTML = data.cooler ? '<span class="text-cyan-500">● ON</span>' : '<span class="text-red-500">○ OFF</span>';
                document.getElementById('pidStatus').innerHTML = data.pid ? '<span class="text-purple-500">● ACTIVE</span>' : '<span class="text-gray-400">○ OFF</span>';
                document.getElementById('timerStatus').innerHTML = data.timer ? '<span class="text-yellow-500">⏱️ RUN (' + data.timerRemaining + 'm)</span>' : '<span class="text-gray-400">○ IDLE</span>';
                
                document.getElementById('lampLed').className = 'w-3 h-3 rounded-full ' + (data.lamp ? 'led-green' : 'bg-gray-400');
                document.getElementById('coolerLed').className = 'w-3 h-3 rounded-full ' + (data.cooler ? 'led-blue' : 'bg-gray-400');
                document.getElementById('pidLed').className = 'w-3 h-3 rounded-full ' + (data.pid ? 'led-purple' : 'bg-gray-400');
                document.getElementById('timerLed').className = 'w-3 h-3 rounded-full ' + (data.timer ? 'led-yellow' : 'bg-gray-400');
                
                const fanNames = ['Off', 'Low', 'High'];
                document.getElementById('fanSpeedText').innerHTML = 'Current: <span class="font-bold">' + fanNames[data.fanSpeed] + '</span>';
                
                document.getElementById('wifiStrength').innerHTML = data.wifiRSSI + ' dBm';
                
                if (data.emergency) {
                    document.getElementById('emergencyBadge').classList.remove('hidden');
                } else {
                    document.getElementById('emergencyBadge').classList.add('hidden');
                }
                
                if (data.logs && data.logs.length) {
                    const logDiv = document.getElementById('eventLog');
                    logDiv.innerHTML = data.logs.map(log => '<div class="text-gray-600 dark:text-gray-400 border-l-2 border-blue-500 pl-2">🔹 ' + log + '</div>').join('');
                }
            } catch(e) {
                console.log('Fetch error:', e);
            }
        }
        
        async function sendCmd(cmd) {
            await fetch('/cmd?action=' + cmd);
            setTimeout(fetchStatus, 150);
        }
        
        async function setTargetTemp(temp) {
            await fetch('/set?target=' + temp);
            setTimeout(fetchStatus, 150);
        }
        
        async function setFanSpeed(speed) {
            await fetch('/fan?speed=' + speed);
            setTimeout(fetchStatus, 150);
        }
        
        function openTimerModal() {
            document.getElementById('timerModal').classList.remove('hidden');
            document.getElementById('timerModal').classList.add('flex');
        }
        
        function closeTimerModal() {
            document.getElementById('timerModal').classList.add('hidden');
            document.getElementById('timerModal').classList.remove('flex');
        }
        
        async function startTimerFromModal() {
            const minutes = document.getElementById('timerMinutes').value;
            await fetch('/timer?minutes=' + minutes);
            closeTimerModal();
            setTimeout(fetchStatus, 150);
        }
        
        setInterval(fetchStatus, 2000);
        fetchStatus();
    </script>
</body>
</html>
)rawliteral";

void handleRoot() {
  server.send(200, "text/html", webPage);
}

void handleStatus() {
  server.send(200, "application/json", getSystemStatusJSON());
}

void handleCmd() {
  String action = server.arg("action");
  
  if (action == "lamp") {
    setLamp(!lampState);
  } else if (action == "cooler") {
    if (!pidMode && !timerActive && !emergencyStop) {
      if (coolerActive) requestCoolerOff();
      else requestCoolerOn();
    }
  } else if (action == "pid") {
    pidMode = !pidMode;
    Serial.println(pidMode ? CMD_PID_ON : CMD_PID_OFF);
    addEvent(pidMode ? "PID Mode ENABLED via Web" : "PID Mode DISABLED via Web");
    if (!pidMode && coolerActive && !timerActive) {
      requestCoolerOff();
    }
  } else if (action == "timer_cancel") {
    cancelTimer();
    addEvent("Timer cancelled from Web");
  } else if (action == "emergency") {
    if (!emergencyStop) emergencyStopAll();
    else resetFromEmergency();
  }
  
  server.send(200, "text/plain", "OK");
}

void handleSetTarget() {
  if (server.hasArg("target")) {
    float newTarget = server.arg("target").toFloat();
    if (newTarget >= minTargetTemp && newTarget <= maxTargetTemp) {
      targetTemp = newTarget;
      addEvent("Target temp set to " + String(targetTemp) + "°C");
    }
  }
  server.send(200, "text/plain", "OK");
}

void handleSetFan() {
  if (server.hasArg("speed")) {
    int speed = server.arg("speed").toInt();
    if (speed >= 0 && speed <= 2) {
      setFanSpeed(speed);
    }
  }
  server.send(200, "text/plain", "OK");
}

void handleTimer() {
  if (server.hasArg("minutes")) {
    unsigned long minutes = server.arg("minutes").toInt();
    if (minutes > 0 && minutes <= maxTimerMinutes) {
      if (!emergencyStop) {
        startTimerWithMinutes(minutes);
      }
    }
  }
  server.send(200, "text/plain", "OK");
}

void setupWebServer() {
  server.on("/", handleRoot);
  server.on("/status", handleStatus);
  server.on("/cmd", handleCmd);
  server.on("/set", handleSetTarget);
  server.on("/fan", handleSetFan);
  server.on("/timer", handleTimer);
  server.begin();
  addEvent("Web server started");
}

void handleWebClient() {
  server.handleClient();
}

#endif
