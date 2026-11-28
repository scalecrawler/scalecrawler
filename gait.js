const period = 1 / 0.6;
const colors = ["#d7ee8a", "#f5c283", "#8edbd2", "#d7aefa"];
const angle = (time, joint) => 25 * Math.sin(2 * Math.PI * 0.6 * time - joint * 0.9);

const body = document.querySelector("#body");
const drawing = body.getContext("2d");
const toggle = document.querySelector("#pause");
let running = !matchMedia("(prefers-reduced-motion: reduce)").matches;
let elapsed = 0;
let lastFrame;
let frameRequest;

function drawBody(time) {
  drawing.clearRect(0, 0, body.width, body.height);
  drawing.fillStyle = "#44583a";
  for (let x = 12; x < body.width; x += 22) {
    for (let y = 12; y < body.height; y += 22) {
      drawing.fillRect(x, y, 2, 2);
    }
  }

  let x = 98;
  let y = 150;
  let heading = 0;
  for (let segment = 0; segment < 5; segment++) {
    if (segment > 0) heading += angle(time, segment - 1) * Math.PI / 180;
    const nextX = x + 83 * Math.cos(heading);
    const nextY = y + 83 * Math.sin(heading);
    drawing.lineCap = "round";
    drawing.lineWidth = segment === 0 ? 44 : 32;
    drawing.strokeStyle = segment === 0 ? "#d7ee8a" : "#a8c074";
    drawing.beginPath();
    drawing.moveTo(x, y);
    drawing.lineTo(nextX, nextY);
    drawing.stroke();
    if (segment > 0) {
      drawing.fillStyle = "#283720";
      drawing.beginPath();
      drawing.arc(x, y, 9, 0, Math.PI * 2);
      drawing.fill();
    }
    x = nextX;
    y = nextY;
  }
}

function animate(now) {
  if (!running) return;
  if (lastFrame !== undefined) elapsed = (elapsed + (now - lastFrame) / 1000) % period;
  lastFrame = now;
  drawBody(elapsed);
  frameRequest = requestAnimationFrame(animate);
}

toggle.textContent = running ? "Pause" : "Play";
toggle.addEventListener("click", () => {
  running = !running;
  toggle.textContent = running ? "Pause" : "Play";
  if (running) {
    lastFrame = undefined;
    frameRequest = requestAnimationFrame(animate);
  } else {
    cancelAnimationFrame(frameRequest);
  }
});
drawBody(0);
if (running) frameRequest = requestAnimationFrame(animate);

const chart = document.querySelector("#chart");
const graph = chart.getContext("2d");
const left = 61;
const width = 519;
const getY = degrees => 123 - (degrees - 130) * 3.2;
graph.font = "17px system-ui";
graph.fillStyle = "#c3cbb9";
for (const degrees of [105, 130, 155]) {
  const y = getY(degrees);
  graph.fillText(degrees + "°", 5, y + 6);
  graph.strokeStyle = "#506148";
  graph.beginPath();
  graph.moveTo(left, y);
  graph.lineTo(left + width, y);
  graph.stroke();
}
graph.fillText("0 s", left, 241);
graph.fillText("1.67 s", left + width - 48, 241);

colors.forEach((color, joint) => {
  graph.beginPath();
  graph.strokeStyle = color;
  graph.lineWidth = 3;
  for (let x = 0; x <= width; x++) {
    const y = getY(130 + angle(period * x / width, joint));
    if (x === 0) graph.moveTo(left, y);
    else graph.lineTo(left + x, y);
  }
  graph.stroke();
  const label = document.createElement("span");
  label.textContent = "Joint " + (joint + 1);
  label.style.color = color;
  document.querySelector("#legend").append(label);
});
