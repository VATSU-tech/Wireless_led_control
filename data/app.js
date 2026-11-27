const list = document.getElementById('leds');
const statusEl = document.getElementById('status');
let leds = [];

async function refresh() {
  try {
    const response = await fetch('/api/leds', { cache: 'no-store' });
    if (!response.ok) throw new Error(response.status);
    leds = await response.json();
    render();
    statusEl.textContent = 'Connecte';
  } catch (error) {
    statusEl.textContent = 'Erreur de connexion';
  }
}

function render() {
  list.replaceChildren();
  if (leds.length === 0) {
    list.textContent = 'Aucune LED configuree';
    return;
  }
  leds.forEach((led, index) => {
    const card = document.createElement('section');
    card.className = led.state ? 'card on' : 'card';

    const title = document.createElement('h2');
    title.textContent = led.name;
    const badge = document.createElement('span');
    badge.className = 'badge';
    badge.textContent = led.state ? 'ON' : 'OFF';
    title.appendChild(badge);

    const controls = document.createElement('div');
    controls.className = 'controls';
    [['on', 'Allumer'], ['off', 'Eteindre'], ['toggle', 'Inverser']].forEach(([action, label]) => {
      const button = document.createElement('button');
      button.className = action;
      button.textContent = label;
      button.addEventListener('click', () => setLed(index, action));
      controls.appendChild(button);
    });

    card.appendChild(title);
    card.appendChild(controls);
    list.appendChild(card);
  });
}

async function setLed(index, action) {
  statusEl.textContent = 'Envoi...';
  try {
    const response = await fetch('/api/led/' + index + '/' + action, { cache: 'no-store' });
    if (!response.ok) throw new Error(response.status);
    leds[index] = await response.json();
    render();
    statusEl.textContent = 'Connecte';
  } catch (error) {
    statusEl.textContent = 'Erreur de connexion';
  }
}

refresh();
setInterval(refresh, 5000);
