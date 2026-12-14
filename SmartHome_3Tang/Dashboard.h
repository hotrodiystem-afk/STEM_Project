#pragma once

const char DASHBOARD[] PROGMEM = R"HTML(
<!doctype html>
<html lang="vi">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<meta name="theme-color" content="#163d35">
<title>Bảng điều khiển nhà thông minh | DIY STEM</title>
<style>
:root{color-scheme:light;--ink:#193230;--muted:#4c6763;--line:#d7e5dc;--green:#155b48;--paper:#f2f6ef}
*{box-sizing:border-box}body{margin:0;background:var(--paper);color:var(--ink);font:16px/1.5 system-ui,sans-serif}
header{background:#163d35;color:white;border-bottom:5px solid #a9cb83}
.wrap{max-width:1060px;margin:auto;padding:24px clamp(16px,4vw,38px)}
header p,h1,h2,h3{margin:0}header p{color:#c0e1c3;font-size:.86rem;font-weight:700;letter-spacing:.12em}
h1{font-size:clamp(1.8rem,5vw,3rem);line-height:1.2;margin:.25em 0}
main{display:grid;gap:16px}.floor{background:#fff;border:1px solid var(--line);border-radius:16px;padding:20px}
.floorhead{display:flex;gap:12px;align-items:center;margin-bottom:14px}.level{background:#e4efdd;color:var(--green);font-size:.82rem;font-weight:750;padding:5px 9px;border-radius:7px;white-space:nowrap}
h2{font-size:1.2rem;line-height:1.25}.grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(min(100%,240px),1fr));gap:12px}
.box{background:#f7faf6;border:1px solid var(--line);border-radius:12px;padding:12px}.box p{margin:4px 0 8px}.data{display:flex;flex-wrap:wrap;gap:8px 14px;margin:0 0 14px}
.data div{background:#eef4ec;padding:6px 10px;border-radius:8px}.data dt,.caption{font-size:.82rem;color:var(--muted)}.data dd{margin:0;font-weight:700}
.controls{display:flex;gap:6px;flex-wrap:wrap}button{font:inherit;font-size:.87rem;font-weight:650;min-height:40px;border:1px solid #9db6a5;border-radius:8px;background:white;color:var(--green);padding:6px 12px;cursor:pointer}
button:hover:not(:disabled){background:#dcecdf}button:disabled{opacity:.45;cursor:default}
#status,#feedback{margin:0;color:var(--muted)}#feedback{min-height:1.5em}#alarm{background:#fae2d8;color:#802a1c;border-radius:9px;padding:10px 14px;margin:0}
#camera img{display:block;width:100%;max-width:500px;border-radius:8px;margin-top:10px}#camera{margin-top:12px}
html{scroll-padding-top:70px}.wrap{max-width:1160px}
header{background:linear-gradient(120deg,#102d2b,#1f5143);border-bottom:0}
header .wrap{padding-block:28px}.hero{display:flex;gap:20px;align-items:center;justify-content:space-between;flex-wrap:wrap}
header .sub{color:#d6e8df;letter-spacing:0;font-size:.95rem;font-weight:450}
.connection{border:1px solid #75968a;border-radius:999px;background:#183c33;padding:8px 13px;color:white;font-size:.84rem}
.nav{position:sticky;top:0;z-index:2;background:#fbfdf9;border-bottom:1px solid var(--line)}
.nav .wrap{display:flex;flex-wrap:wrap;gap:6px;padding-block:8px}
a{color:var(--green)}.nav a{font-size:.86rem;font-weight:750;text-decoration:none;padding:7px 11px;border-radius:7px}
.nav a:hover,.nav a:focus-visible{background:#e4efdd}.nav .pinlink{margin-left:auto;background:#e4efdd}
.overview{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:10px}
.overview a{text-decoration:none;display:grid;gap:3px;padding:13px 15px;border:1px solid var(--line);background:white;border-radius:12px}
.overview a:hover{border-color:#528471}.overview a span{color:var(--muted);font-size:.81rem}.overview a strong{line-height:1.3}
.floor{box-shadow:0 3px 16px #173d2a08}.floorhead{margin-bottom:16px}.floorhead p{margin:3px 0 0}
.data div{min-width:100px}.data dd{font-size:1.05rem}
.pin{font:650 .82rem ui-monospace,Consolas,monospace;background:#e2f0e6;color:#124637;padding:3px 7px;border-radius:5px;display:inline-block;white-space:nowrap}
.pin.alertpin{background:#fff0da;color:#754703}
.wire-grid{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:10px;margin:14px 0}
.wire-grid .box{display:grid;gap:7px}.wire-grid p{margin:0}
.pin-list{display:grid;gap:6px;margin:0}.pin-list div{display:grid;grid-template-columns:1fr auto;gap:8px;align-items:baseline}
.pin-list dt{font-size:.86rem}.pin-list dd{margin:0;text-align:right}
.notes{background:#f8f4e9;border:1px solid #ebdfc4;padding:12px 14px;border-radius:10px;margin:12px 0 0}
.notes ul{margin:4px 0 0;padding-left:20px}.notes li{margin-top:4px}
.feedback{position:sticky;bottom:8px;background:#163d35;color:white!important;border-radius:9px;padding:9px 14px;z-index:1}
.feedback:empty{display:none}footer{border-top:1px solid var(--line);padding-top:14px}
button:focus-visible,a:focus-visible,summary:focus-visible{outline:3px solid #397e6a;outline-offset:2px}
@media(max-width:750px){.wire-grid{grid-template-columns:1fr}.floor{padding:15px}}
@media(max-width:470px){.overview{grid-template-columns:1fr}.overview a{display:flex;justify-content:space-between}.nav .pinlink{margin-left:0}}
</style>
</head>
<body>
<header><div class="wrap hero"><div><p>DIY STEM · ESP32</p><h1>Nhà thông minh 3 tầng</h1><p class="sub">Theo dõi cảm biến và điều khiển mô hình qua Wi-Fi</p></div><span class="connection" id="connection">Đang kết nối…</span></div></header>
<nav class="nav" aria-label="Điều hướng"><div class="wrap">
<a href="#tong-quan">Tổng quan</a><a href="#tang-3">Tầng 3</a><a href="#tang-2">Tầng 2</a><a href="#tang-1">Tầng 1</a><a class="pinlink" href="#dau-noi">Đấu nối I/O</a>
</div></nav>
<main class="wrap">
<p id="alarm" role="alert" hidden></p>
<section id="tong-quan" class="overview" aria-label="Tổng quan theo tầng">
<a href="#tang-3"><span>Phòng ngủ</span><strong id="summaryTemperature">Chờ nhiệt độ</strong></a>
<a href="#tang-2"><span>Bếp · MQ-2</span><strong id="summaryGas">Chờ tín hiệu</strong></a>
<a href="#tang-1"><span>Nhà xe · HC-SR04</span><strong id="summaryGarage">Chờ khoảng cách</strong></a>
</section>
<section class="floor" id="tang-3">
<div class="floorhead"><span class="level">Tầng 3</span><div><h2>Phòng ngủ và giàn phơi</h2><p class="caption">Khi có mưa, giàn tự thu và nút phơi tạm khóa.</p></div></div>
<dl class="data">
<div><dt>Nhiệt độ</dt><dd id="temperature">—</dd></div><div><dt>Độ ẩm</dt><dd id="humidity">—</dd></div>
<div><dt>Mưa</dt><dd id="rain">—</dd></div>
</dl>
<div class="grid">
<div class="box"><h3>Giàn phơi</h3><p id="laundryIn">—</p><div class="controls">
<button data-target="laundry" data-value="retract" data-need="laundryReady">Thu giàn</button>
<button data-target="laundry" data-value="extend" data-need="extendReady">Phơi ra</button></div></div>
<div class="box"><h3>Phòng ngủ</h3><p>Đèn <strong id="bedLight">—</strong> · Quạt <strong id="bedFan">—</strong></p><div class="controls">
<button data-target="bedLight" data-value="on">Bật đèn</button><button data-target="bedLight" data-value="off">Tắt đèn</button>
<button data-target="bedFan" data-value="on" data-need="bedFan">Bật quạt</button><button data-target="bedFan" data-value="off" data-need="bedFan">Tắt quạt</button></div></div>
</div>
</section>
<section class="floor" id="tang-2">
<div class="floorhead"><span class="level">Tầng 2</span><div><h2>Phòng khách và bếp</h2><p class="caption">Báo trên web và phát còi khi MQ-2 vượt ngưỡng.</p></div></div>
<dl class="data"><div><dt>Khói / khí</dt><dd id="gas">—</dd></div></dl>
<div class="box"><h3>Phòng khách</h3><p>Đèn <strong id="livingLight">—</strong> · Quạt <strong id="livingFan">—</strong></p><div class="controls">
<button data-target="livingLight" data-value="on">Bật đèn</button><button data-target="livingLight" data-value="off">Tắt đèn</button>
<button data-target="livingFan" data-value="on" data-need="livingFan">Bật quạt</button><button data-target="livingFan" data-value="off" data-need="livingFan">Tắt quạt</button></div></div>
</section>
<section class="floor" id="tang-1">
<div class="floorhead"><span class="level">Tầng 1</span><div><h2>Nhà xe</h2><p class="caption">Xe đến gần thì cửa mở. PIR có thể bật đèn tự động.</p></div></div>
<dl class="data">
<div><dt>Khoảng cách</dt><dd id="distance">—</dd></div><div><dt>Chuyển động</dt><dd id="motion">—</dd></div>
<div><dt>Tín hiệu lửa</dt><dd id="flame">—</dd></div>
</dl>
<div class="grid">
<div class="box"><h3>Cửa gara</h3><p id="garageOpen">—</p><div class="controls">
<button data-target="garage" data-value="open" data-need="garageReady">Mở cửa</button>
<button data-target="garage" data-value="close" data-need="closeReady">Đóng cửa</button></div></div>
<div class="box"><h3>Đèn nhà xe</h3><p id="garageLight">—</p><div class="controls">
<button data-target="garageLight" data-value="auto">Theo chuyển động</button>
<button data-target="garageLight" data-value="on">Bật</button><button data-target="garageLight" data-value="off">Tắt</button></div></div>
</div>
<details class="box" id="camera" hidden><summary>Camera nhà xe</summary><img id="stream" alt="Hình ảnh trực tiếp từ nhà xe"></details>
</section>
<section class="floor" id="dau-noi">
<div class="floorhead"><div><h2>Đấu nối I/O theo tầng</h2><p class="caption">ESP32 DevKit 30 chân trên bo DIY STEM. Đọc tên chân in trên bo trước khi nối dây.</p></div></div>
<div class="wire-grid">
<div class="box"><h3>Tầng 3 · Phòng ngủ</h3>
<dl class="pin-list">
<div><dt>DHT11 DATA · có sẵn</dt><dd><span class="pin">GPIO32</span></dd></div>
<div><dt>SG90 giàn phơi SIG · có sẵn</dt><dd><span class="pin">GPIO13</span></dd></div>
<div><dt>Mưa DO</dt><dd><span class="pin">GPIO4</span></dd></div>
<div><dt>Đèn xanh · có sẵn</dt><dd><span class="pin">GPIO25</span></dd></div>
<div><dt>Quạt qua driver</dt><dd><span class="pin alertpin">GPA1</span></dd></div>
</dl></div>
<div class="box"><h3>Tầng 2 · Phòng khách</h3>
<dl class="pin-list">
<div><dt>MQ-2 DO</dt><dd><span class="pin">GPIO39 · VN</span></dd></div>
<div><dt>Đèn vàng · có sẵn</dt><dd><span class="pin">GPIO26</span></dd></div>
<div><dt>Quạt qua driver</dt><dd><span class="pin alertpin">GPA0</span></dd></div>
<div><dt>Còi chung · có sẵn</dt><dd><span class="pin">GPIO14</span></dd></div>
</dl></div>
<div class="box"><h3>Tầng 1 · Nhà xe</h3>
<dl class="pin-list">
<div><dt>HC-SR04 TRIG</dt><dd><span class="pin">GPIO23</span></dd></div>
<div><dt>HC-SR04 ECHO · qua hạ mức</dt><dd><span class="pin">GPIO36 · VP</span></dd></div>
<div><dt>PIR OUT</dt><dd><span class="pin">GPIO35</span></dd></div>
<div><dt>Servo cửa SIG · servo thứ hai</dt><dd><span class="pin">GPIO33</span></dd></div>
<div><dt>Cảm biến lửa DO</dt><dd><span class="pin alertpin">GPA2</span></dd></div>
<div><dt>Đèn đỏ · có sẵn</dt><dd><span class="pin">GPIO27</span></dd></div>
</dl></div>
</div>
<div class="box">
<h3>Bus mở rộng và nguồn</h3>
<p><span class="pin">GPIO21 SDA</span> <span class="pin">GPIO22 SCL</span> → <strong>MCP23017</strong> địa chỉ <code>0x20</code>. Các chân màu vàng GPA0–GPA2 nằm trên MCP23017.</p>
<p><strong>ESP32-CAM</strong> chạy riêng qua Wi-Fi. Nhập địa chỉ luồng hình vào <code>CAMERA_URL</code> để hiện mục Camera trên web.</p>
</div>
<div class="notes">
<strong>Trước khi cấp nguồn</strong>
<ul><li>Nối chung GND cho các khối có dây. Dùng nguồn 5 V đủ dòng cho servo và driver phù hợp cho quạt DC.</li>
<li>Hạ mức ECHO của HC-SR04 và mọi ngõ DO 5 V trước khi đưa vào ngõ logic 3,3 V. GPIO35, GPIO36 và GPIO39 chỉ dùng làm đầu vào.</li>
<li>Bật từng khối mở rộng trong <code>Config.h</code> sau khi đấu và kiểm tra tín hiệu. Bản mặc định dùng phần cứng đã có trên bo.</li></ul>
</div>
</section>
<p id="feedback" class="feedback" role="status"></p>
<footer><p id="status" class="caption">Dấu — nghĩa là chưa có dữ liệu. Trạng thái cửa và giàn là lệnh servo gần nhất. Cảnh báo khói/khí và lửa dùng cho mô hình học tập.</p></footer>
</main>
<script>
const byId = id => document.getElementById(id);
const controls = Array.from(document.querySelectorAll('button[data-target]'));
const set = (id, value) => { byId(id).textContent = value; };
let latest = null, pending = false, polling = false;
const flag = (value, yes, no) => value == null ? '—' : value ? yes : no;
const number = (value, unit) => value == null ? '—' : value.toLocaleString('vi-VN') + unit;
function updateControls() {
  for (const button of controls) {
    const key = button.dataset.need;
    button.disabled = !latest || pending || (key && (key.endsWith('Fan') ? latest[key] == null : latest[key] !== true));
  }
}
function render(s) {
  for (const [name, unit] of [['temperature',' °C'],['humidity',' %'],['distance',' cm']]) set(name, number(s[name],unit));
  set('summaryTemperature', s.temperature == null ? 'Chưa có dữ liệu' : number(s.temperature,' °C'));
  set('summaryGas', s.gas == null ? 'Chưa có tín hiệu' : flag(s.gas,'Vượt ngưỡng','Bình thường'));
  set('summaryGarage', s.distance == null ? 'Chưa có khoảng cách' : number(s.distance,' cm'));
  for (const [name, yes, no] of [
    ['rain','Có mưa','Khô'],['motion','Có','Không'],['gas','Vượt ngưỡng','Bình thường'],
    ['flame','Phát hiện','Bình thường'],['garageOpen','Lệnh mở','Lệnh đóng'],['laundryIn','Lệnh thu','Lệnh phơi'],
    ['livingLight','Bật','Tắt'],['bedLight','Bật','Tắt'],['livingFan','Bật','Tắt'],['bedFan','Bật','Tắt']
  ]) set(name,flag(s[name],yes,no));
  set('garageLight', flag(s.garageLight,'Bật','Tắt') + (s.garageAuto ? ' · Tự động' : ' · Thủ công'));
  const alerts = [s.gas ? 'Khói / khí vượt ngưỡng ở tầng 2' : '', s.flame ? 'Phát hiện tín hiệu lửa ở nhà xe' : ''].filter(Boolean);
  byId('alarm').hidden = !alerts.length;
  set('alarm', alerts.join(' · '));
}
async function poll() {
  if (polling) return;
  polling = true;
  try {
    const response = await fetch('/api/state', {cache:'no-store', signal:AbortSignal.timeout(3500)});
    if (!response.ok) throw Error();
    latest = await response.json();
    render(latest);
    set('connection','Đã kết nối ESP32');
  } catch {
    latest = null;
    set('connection','Mất kết nối · Dữ liệu trên trang có thể đã cũ');
  } finally {
    polling = false;
    updateControls();
  }
}
for (const button of controls) button.addEventListener('click', async () => {
  if (pending || !latest) return;
  pending = true;
  updateControls();
  set('feedback','');
  try {
    const response = await fetch('/api/control', {
      method:'POST', headers:{'X-STEM-Command':'1'},
      body:new URLSearchParams({target:button.dataset.target,value:button.dataset.value}),
      signal:AbortSignal.timeout(3500)
    });
    if (!response.ok) {
      if (response.status === 409) set('feedback','Chưa thể thao tác. Kiểm tra trạng thái mưa, khoảng cách hoặc servo.');
      else if (response.status === 503) set('feedback','Bộ mở rộng điều khiển quạt chưa sẵn sàng.');
      else set('feedback','ESP32 từ chối lệnh điều khiển.');
    }
  } catch {
    set('feedback','Kết nối gián đoạn. Xem lại trạng thái thiết bị.');
  } finally {
    await poll();
    pending = false;
    updateControls();
  }
});
async function setupCamera() {
  try {
    const result = await fetch('/api/camera');
    if (!result.ok) return;
    const address = (await result.text()).trim();
    if (!address) return;
    const url = new URL(address);
    if (url.protocol !== 'http:' && url.protocol !== 'https:') return;
    const panel = byId('camera');
    panel.hidden = false;
    panel.addEventListener('toggle', () => {
      if (panel.open) byId('stream').src = url.href;
      else byId('stream').removeAttribute('src');
    });
  } catch {}
}
updateControls();
poll();
setupCamera();
setInterval(poll, 1200);
</script>
</body>
</html>
)HTML";
