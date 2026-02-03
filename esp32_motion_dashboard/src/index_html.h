#ifndef INDEX_HTML_H
#define INDEX_HTML_H

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML><html>
<head>
  <title>ESP32 Motion Dashboard</title>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <link rel="icon" href="data:,">
  <style>
    body { font-family: 'Segoe UI', sans-serif; text-align: center; background-color: #121212; color: #ffffff; margin: 0; padding: 20px; }
    h1 { color: #bb86fc; }
    .grid { display: grid; grid-template-columns: repeat(auto-fit, minmax(200px, 1fr)); gap: 20px; margin-top: 20px; }
    .card { background-color: #1e1e1e; padding: 20px; border-radius: 12px; box-shadow: 0 4px 6px rgba(0,0,0,0.3); }
    .label { font-size: 1.2rem; color: #b0b0b0; }
    .value { font-size: 2rem; font-weight: bold; color: #03dac6; margin-top: 10px; }
    .value.text { font-size: 1.5rem; }
    .tilt-vals { font-size: 1rem; color: #cf6679; display: flex; justify-content: space-around; margin-top: 10px; }
    .arrow { font-size: 4rem; color: #bb86fc; transition: transform 0.2s ease-out; display: inline-block; }
  </style>
</head>
<body>
  <h1>ESP32 Motion Dashboard</h1>
  
  <div class="grid">
    <div class="card">
      <div class="label">Direction</div>
      <div id="direction" class="value text">--</div>
      <div id="arrowWrapper"><div id="arrow" class="arrow">&#8593;</div></div>
    </div>
    
    <div class="card">
      <div class="label">Heading</div>
      <div class="value"><span id="heading">0</span>&deg;</div>
    </div>
    
    <div class="card">
      <div class="label">Motion State</div>
      <div id="motion" class="value text">STILL</div>
    </div>
    
    <div class="card">
      <div class="label">Tilt (X, Y, Z)</div>
      <div class="tilt-vals">
        <div>X: <span id="ax">0.0</span></div>
        <div>Y: <span id="ay">0.0</span></div>
        <div>Z: <span id="az">0.0</span></div>
      </div>
    </div>
  </div>

<script>
setInterval(function() {
  fetch("/data")
    .then(response => response.json())
    .then(data => {
      document.getElementById("direction").innerText = data.direction;
      document.getElementById("heading").innerText = data.heading.toFixed(1);
      document.getElementById("motion").innerText = data.motion;
      
      document.getElementById("ax").innerText = data.tilt.x.toFixed(2);
      document.getElementById("ay").innerText = data.tilt.y.toFixed(2);
      document.getElementById("az").innerText = data.tilt.z.toFixed(2);
      
      // Rotate arrow
      // 0 deg = North (Up). CSS Rotate 0 is Up? 
      // Unicode Up Arrow is defaults. Transform rotate is clockwise.
      // So if heading is 90 (East), verify rotation.
      document.getElementById("arrow").style.transform = `rotate(${data.heading}deg)`;
    });
}, 200);
</script>
</body>
</html>
)rawliteral";

#endif
