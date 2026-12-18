// Archivo: pagina.h
const char PAGINA[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="es">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1, maximum-scale=1, user-scalable=no">
  <title>Control de Carrito ESP32</title>
  <style>
    :root {
      --bg: #121212;
      --card-bg: #1e1e1e;
      --text: #ffffff;
      --text-muted: #a0a0a0;
      --primary: #007bff;
      --danger: #dc3545;
      --success: #28a745;
      --surface: #2d2d2d;
    }
    
    body {
      font-family: 'Segoe UI', Roboto, Helvetica, Arial, sans-serif;
      background-color: var(--bg);
      color: var(--text);
      text-align: center;
      margin: 0;
      padding: 20px 15px;
      display: flex;
      flex-direction: column;
      align-items: center;
      min-height: 100vh;
    }

    h1 {
      font-size: 1.5rem;
      margin-top: 0;
      margin-bottom: 20px;
      font-weight: 600;
      letter-spacing: 1px;
    }

    /* Tarjetas (Cards) */
    .card {
      background: var(--card-bg);
      border-radius: 20px;
      padding: 20px;
      width: 100%;
      max-width: 380px;
      box-shadow: 0 8px 24px rgba(0,0,0,0.4);
      margin-bottom: 20px;
      box-sizing: border-box;
    }

    /* Botón de Micrófono */
    #mic {
      width: 120px;
      height: 120px;
      border-radius: 50%;
      border: none;
      font-size: 1.2rem;
      font-weight: bold;
      background: var(--primary);
      color: white;
      margin: 10px auto 20px auto;
      display: flex;
      flex-direction: column;
      align-items: center;
      justify-content: center;
      gap: 8px;
      cursor: pointer;
      box-shadow: 0 4px 15px rgba(0, 123, 255, 0.4);
      transition: all 0.3s ease;
    }
    #mic:active { transform: scale(0.95); }
    #mic.on {
      background: var(--danger);
      box-shadow: 0 0 20px rgba(220, 53, 69, 0.6);
      animation: pulse 1.5s infinite;
    }
    @keyframes pulse {
      0% { box-shadow: 0 0 0 0 rgba(220, 53, 69, 0.7); }
      70% { box-shadow: 0 0 0 20px rgba(220, 53, 69, 0); }
      100% { box-shadow: 0 0 0 0 rgba(220, 53, 69, 0); }
    }

    /* Panel de Estado */
    .status-panel {
      display: flex;
      flex-direction: column;
      gap: 8px;
      font-size: 0.95rem;
      background: var(--surface);
      padding: 15px;
      border-radius: 12px;
      margin-bottom: 20px;
    }
    .status-row {
      display: flex;
      justify-content: space-between;
      border-bottom: 1px solid rgba(255,255,255,0.05);
      padding-bottom: 5px;
    }
    .status-row:last-child { border: none; padding-bottom: 0; }
    .status-label { color: var(--text-muted); }
    .status-val { font-weight: bold; color: var(--success); }

    /* Control D-Pad */
    .d-pad {
      display: grid;
      grid-template-columns: repeat(3, 70px);
      grid-template-rows: repeat(3, 70px);
      gap: 10px;
      justify-content: center;
      margin-top: 10px;
    }
    .d-pad button {
      border: none;
      border-radius: 15px;
      background: var(--surface);
      color: var(--text);
      font-size: 1.8rem;
      display: flex;
      align-items: center;
      justify-content: center;
      box-shadow: 0 4px 6px rgba(0,0,0,0.3);
      transition: background 0.1s, transform 0.1s;
      cursor: pointer;
    }
    .d-pad button:active {
      background: #444;
      transform: translateY(2px);
      box-shadow: 0 1px 3px rgba(0,0,0,0.3);
    }
    .btn-up { grid-column: 2; grid-row: 1; border-radius: 15px 15px 5px 5px !important;}
    .btn-left { grid-column: 1; grid-row: 2; border-radius: 15px 5px 5px 15px !important;}
    .btn-stop { grid-column: 2; grid-row: 2; background: var(--danger) !important; font-size: 1.2rem !important; font-weight:bold;}
    .btn-right { grid-column: 3; grid-row: 2; border-radius: 5px 15px 15px 5px !important;}
    .btn-down { grid-column: 2; grid-row: 3; border-radius: 5px 5px 15px 15px !important;}

    /* Slider de Velocidad */
    .slider-container {
      margin-top: 25px;
    }
    input[type=range] {
      -webkit-appearance: none;
      width: 100%;
      background: transparent;
      margin: 15px 0;
    }
    input[type=range]::-webkit-slider-runnable-track {
      width: 100%;
      height: 8px;
      cursor: pointer;
      background: var(--surface);
      border-radius: 5px;
    }
    input[type=range]::-webkit-slider-thumb {
      height: 24px;
      width: 24px;
      border-radius: 50%;
      background: var(--primary);
      cursor: pointer;
      -webkit-appearance: none;
      margin-top: -8px;
      box-shadow: 0 2px 5px rgba(0,0,0,0.5);
    }
    .help-text {
      font-size: 0.8rem;
      color: var(--text-muted);
      margin-top: 20px;
      line-height: 1.4;
    }
  </style>
</head>
<body>

  <div class="card">
    <h1>🏎️ Rover ESP32</h1>
    
    <button id="mic">
      <span style="font-size: 2rem;">🎤</span>
      <span id="mic-text">Escuchar</span>
    </button>

    <div class="status-panel">
      <div class="status-row">
        <span class="status-label">Comando de voz:</span>
        <span class="status-val" id="oido" style="color: #fff;">-</span>
      </div>
      <div class="status-row">
        <span class="status-label">Enviado a ESP32:</span>
        <span class="status-val" id="env" style="color: var(--primary);">-</span>
      </div>
      <div class="status-row">
        <span class="status-label">Estado del Motor:</span>
        <span class="status-val" id="est">detenido</span>
      </div>
    </div>
  </div>

  <div class="card">
    <div class="d-pad">
      <button class="btn-up" onclick="cmd('adelante')">⬆️</button>
      <button class="btn-left" onclick="cmd('izquierda')">⬅️</button>
      <button class="btn-stop" onclick="cmd('alto')">STOP</button>
      <button class="btn-right" onclick="cmd('derecha')">➡️</button>
      <button class="btn-down" onclick="cmd('atras')">⬇️</button>
    </div>

    <div class="slider-container">
      <div style="display: flex; justify-content: space-between;">
        <span class="status-label">Velocidad</span>
        <span class="status-val" id="vv" style="color: var(--text);">200</span>
      </div>
      <input type="range" min="80" max="255" value="200" id="vel" oninput="document.getElementById('vv').textContent=this.value" onchange="cmd('vel',this.value)">
    </div>
  </div>

  <div class="help-text">
    Comandos de voz soportados:<br>
    <i>"adelante", "atrás", "izquierda", "derecha", "alto", "rápido", "lento"</i>
  </div>

<script>
  // Función para enviar comandos al ESP32
  function cmd(c, v){
    const url = '/cmd?c=' + c + (v ? '&v=' + v : '') + '&t=' + Date.now();
    document.getElementById('env').textContent = c + ' ...';
    
    fetch(url, {cache:'no-store'})
      .then(r => r.text())
      .then(t => {
        document.getElementById('est').textContent = t.split(' ')[0]; // Muestra solo la primera palabra
        document.getElementById('env').textContent = c + ' ✔';
      })
      .catch(err => {
        document.getElementById('env').textContent = 'Error de conexión';
        setTimeout(() => cmd(c, v), 500); // reintenta
      });
  }

  // Interpretar el texto del micrófono
  function interpretar(texto){
    texto = texto.toLowerCase().normalize('NFD').replace(/[\u0300-\u036f]/g,'').trim();
    document.getElementById('oido').textContent = `"${texto}"`;
    
    const velSlider = document.getElementById('vel');
    const vvText = document.getElementById('vv');

    if (/(adelante|avanza|frente|sigue)/.test(texto)) return cmd('adelante');
    if (/(atras|reversa|retrocede)/.test(texto))      return cmd('atras');
    if (/izquierda/.test(texto))                      return cmd('izquierda');
    if (/derecha/.test(texto))                        return cmd('derecha');
    if (/(alto|para|deten|stop|frena)/.test(texto))   return cmd('alto');
    
    if (/(rapido|acelera)/.test(texto)) { 
      velSlider.value = 255; 
      vvText.textContent = 255; 
      return cmd('vel', 255); 
    }
    if (/(lento|despacio)/.test(texto)) { 
      velSlider.value = 120; 
      vvText.textContent = 120; 
      return cmd('vel', 120); 
    }
    
    document.getElementById('env').textContent = 'Comando no reconocido';
  }

  // Configuración de Reconocimiento de Voz
  const SR = window.SpeechRecognition || window.webkitSpeechRecognition;
  const micBtn = document.getElementById('mic');
  const micText = document.getElementById('mic-text');
  let rec = null, activo = false;

  if (!SR) {
    micText.textContent = 'No Soportado';
    micBtn.disabled = true;
    micBtn.style.background = '#555';
  } else {
    rec = new SR();
    rec.lang = 'es-ES';
    rec.continuous = true;
    rec.interimResults = false;
    
    rec.onresult = e => {
      for (let i = e.resultIndex; i < e.results.length; i++) {
        if (e.results[i].isFinal) interpretar(e.results[i][0].transcript);
      }
    };
    
    rec.onerror = e => { document.getElementById('oido').textContent = 'Error: ' + e.error; };
    rec.onend = () => { if (activo) rec.start(); }; 

    micBtn.onclick = () => {
      activo = !activo;
      if (activo) { 
        rec.start(); 
        micBtn.classList.add('on'); 
        micText.textContent = 'Detener'; 
      } else { 
        rec.stop();  
        micBtn.classList.remove('on'); 
        micText.textContent = 'Escuchar'; 
      }
    };
  }
</script>
</body>
</html>
)rawliteral";