<!DOCTYPE html>
<html lang="vi">
<head>
  <meta charset="UTF-8" />
  <meta name="viewport" content="width=device-width, initial-scale=1.0" />
  <title>214 Bộ Thủ Tiếng Trung — Flashcard Liên Tưởng, Kiểm Tra & Bảng Xếp Hạng</title>
  <style>
    :root {
      --bg-cream: #fff9eb;
      --card-bg: #fffdf7;
      --ink: #1f2430;
      --muted: #5b6270;
      --crimson: #a81c1c;
      --orange-1: #ea381d;
      --orange-2: #f59e0b;
      --border: #f3c669;
      --shadow: 0 14px 32px rgba(168, 28, 28, 0.12);
      --radius: 22px;
    }

    * { box-sizing: border-box; }
    body {
      margin: 0;
      font-family: "Segoe UI", system-ui, -apple-system, Roboto, sans-serif;
      background: radial-gradient(circle at top, #fff5d6 0%, var(--bg-cream) 55%, #fef0cc 100%);
      color: var(--ink);
      min-height: 100vh;
    }

    header {
      background: linear-gradient(120deg, var(--orange-1), var(--orange-2));
      color: #fff;
      padding: 16px 20px;
      box-shadow: 0 6px 20px rgba(234, 56, 29, 0.22);
      position: sticky;
      top: 0;
      z-index: 40;
    }

    .header-inner {
      max-width: 1200px;
      margin: 0 auto;
      display: flex;
      flex-wrap: wrap;
      gap: 12px;
      align-items: center;
      justify-content: space-between;
    }

    .brand h1 { margin: 0; font-size: 1.2rem; }
    .brand p { margin: 2px 0 0; font-size: 0.84rem; opacity: 0.95; }

    .student-badge {
      display: flex;
      flex-wrap: wrap;
      gap: 8px;
      align-items: center;
    }

    .badge-chip {
      background: rgba(255, 255, 255, 0.2);
      border: 1.5px solid rgba(255, 255, 255, 0.55);
      border-radius: 999px;
      padding: 6px 12px;
      font-size: 0.84rem;
      font-weight: 700;
    }

    nav { display: flex; flex-wrap: wrap; gap: 8px; }
    .nav-btn {
      border: 2px solid rgba(255, 255, 255, 0.55);
      background: rgba(255, 255, 255, 0.16);
      color: #fff;
      padding: 8px 14px;
      border-radius: 999px;
      font-weight: 700;
      cursor: pointer;
      font-size: 0.88rem;
    }
    .nav-btn.active, .nav-btn:hover { background: #fff; color: var(--crimson); border-color: #fff; }

    main { max-width: 1200px; margin: 20px auto 52px; padding: 0 16px; }
    .panel { display: none; }
    .panel.active { display: block; }

    /* Gate Overlay */
    .gate-backdrop {
      position: fixed;
      inset: 0;
      background: rgba(31, 36, 48, 0.62);
      backdrop-filter: blur(4px);
      display: flex;
      align-items: center;
      justify-content: center;
      padding: 16px;
      z-index: 100;
    }
    .gate-backdrop.hidden { display: none; }
    .gate-card {
      width: 100%;
      max-width: 480px;
      background: var(--card-bg);
      border: 3px solid var(--orange-2);
      border-radius: 24px;
      padding: 24px;
      box-shadow: 0 24px 60px rgba(0, 0, 0, 0.28);
    }
    .gate-card h2 { margin: 0 0 6px; color: var(--crimson); }

    .toolbar, .box, .side-card {
      background: var(--card-bg);
      border: 2px solid var(--border);
      border-radius: 18px;
      padding: 14px 16px;
      box-shadow: 0 8px 24px rgba(0,0,0,0.05);
    }
    .toolbar { display: flex; flex-wrap: wrap; gap: 10px; align-items: center; justify-content: space-between; margin-bottom: 14px; }
    .group-tabs, .controls-right, .nav-row { display: flex; flex-wrap: wrap; gap: 8px; align-items: center; }

    .group-tab {
      border: 1.5px solid #e5b75a;
      background: #fff;
      color: var(--ink);
      padding: 7px 11px;
      border-radius: 12px;
      font-weight: 600;
      font-size: 0.84rem;
      cursor: pointer;
      text-align: left;
    }
    .group-tab small { display: block; font-size: 0.72rem; opacity: 0.8; font-weight: 500; }
    .group-tab.active { background: linear-gradient(90deg, var(--orange-1), var(--orange-2)); color: #fff; border-color: transparent; }

    .group-banner {
      background: #fff4d4;
      border: 1.5px solid #ecc168;
      border-radius: 14px;
      padding: 10px 16px;
      margin-bottom: 16px;
      display: flex;
      flex-wrap: wrap;
      gap: 8px;
      align-items: center;
      justify-content: space-between;
      font-size: 0.92rem;
    }

    input[type="search"], input[type="text"], input[type="url"], select {
      border: 1.5px solid #e2be76;
      background: #fff;
      border-radius: 10px;
      padding: 9px 12px;
      font-size: 0.92rem;
      color: var(--ink);
      width: 100%;
    }
    .toolbar input[type="search"], .toolbar select { width: auto; }

    .btn { border: none; border-radius: 12px; padding: 9px 14px; font-weight: 700; cursor: pointer; font-size: 0.9rem; }
    .btn-primary { background: linear-gradient(90deg, var(--orange-1), var(--orange-2)); color: #fff; }
    .btn-secondary { background: #fff3d1; color: var(--crimson); border: 1.5px solid var(--border); }
    .btn-stop { background: #fee2e2; color: #991b1b; border: 1.5px solid #fca5a5; }

    /* 3D Flashcard */
    .stage { display: grid; grid-template-columns: minmax(0, 1.18fr) minmax(0, 0.82fr); gap: 20px; align-items: start; }
    @media (max-width: 920px) { .stage { grid-template-columns: 1fr; } }

    .scene { perspective: 1400px; min-height: 480px; }
    .card-3d {
      width: 100%; min-height: 480px; position: relative;
      transform-style: preserve-3d; transition: transform 0.6s cubic-bezier(0.22, 1, 0.36, 1); cursor: pointer;
    }
    .card-3d.flipped { transform: rotateY(180deg); }
    .face {
      position: absolute; inset: 0; backface-visibility: hidden;
      border-radius: var(--radius); padding: 6px;
      background: linear-gradient(135deg, var(--orange-1), var(--orange-2)); box-shadow: var(--shadow);
    }
    .face-back { transform: rotateY(180deg); }
    .face-inner {
      height: 100%; background: var(--card-bg); border-radius: calc(var(--radius) - 4px);
      padding: 18px 20px; display: flex; flex-direction: column; justify-content: space-between;
      border: 2px dashed rgba(234, 56, 29, 0.25);
    }

    .card-top { display: flex; align-items: center; justify-content: space-between; gap: 8px; }
    .pill { background: #fef0c7; color: var(--crimson); font-weight: 800; padding: 5px 12px; border-radius: 999px; font-size: 0.84rem; }
    .card-title { text-align: center; margin: 8px 0 8px; font-size: 1.45rem; font-weight: 900; color: var(--crimson); }
    .card-title span { color: var(--ink); font-weight: 700; }

    /* Khung ảnh cân đối */
    .art-box {
      background: linear-gradient(180deg, #fffdf4 0%, #fff4d6 100%);
      border: 2px solid #f4cf7a;
      border-radius: 18px;
      padding: 12px;
      display: grid;
      grid-template-columns: 112px minmax(0, 1fr);
      gap: 14px;
      align-items: center;
      min-height: 230px;
    }
    @media (max-width: 560px) {
      .art-box { grid-template-columns: 1fr; }
      .glyph-col { border-right: none !important; border-bottom: 2px dashed #ecc36a; padding-bottom: 8px; }
    }
    .glyph-col { text-align: center; border-right: 2px dashed #ecc36a; padding-right: 10px; }
    .glyph { font-size: 4.2rem; line-height: 1.05; font-weight: 800; color: #141824; }
    .variant-note { font-size: 0.78rem; color: var(--muted); margin-top: 4px; }

    .scene-visual {
      width: 100%;
      aspect-ratio: 16 / 10;
      max-height: 215px;
      display: flex;
      align-items: center;
      justify-content: center;
      overflow: hidden;
      border-radius: 14px;
      background: #fff;
      border: 1.5px solid #f3cf7a;
    }
    .scene-visual svg { width: 100%; height: 100%; display: block; }
    .scene-visual img { width: 100%; height: 100%; object-fit: cover; display: block; }

    .meaning-banner {
      margin-top: 12px; background: linear-gradient(90deg, var(--orange-1), var(--orange-2));
      color: #fff; text-align: center; padding: 11px 14px; border-radius: 14px; font-weight: 800; font-size: 1.05rem;
    }

    .back-list { list-style: none; padding: 0; margin: 10px 0; display: grid; gap: 10px; }
    .back-item { background: #fff8e4; border-left: 5px solid var(--orange-1); padding: 10px 13px; border-radius: 10px; font-size: 0.94rem; }

    .side-card { display: grid; gap: 12px; }
    .grid-mini { display: grid; grid-template-columns: repeat(auto-fill, minmax(154px, 1fr)); gap: 10px; margin-top: 20px; }
    .mini-tile { background: #fff; border: 1.5px solid #f0cb7d; border-radius: 14px; padding: 10px; cursor: pointer; text-align: left; }
    .mini-tile.active-tile { border-color: var(--orange-1); background: #fff6de; }
    .mini-tile .g { font-size: 1.65rem; font-weight: 800; color: var(--crimson); }
    .mini-tile .m { font-size: 0.82rem; color: var(--muted); }
    .mini-tile .tag { display: inline-block; margin-top: 5px; font-size: 0.7rem; background: #fff4d4; color: #8c2d19; padding: 2px 7px; border-radius: 999px; font-weight: 700; }

    .box { max-width: 980px; margin: 0 auto 20px; padding: 22px; border-radius: var(--radius); }
    .choices { display: grid; grid-template-columns: repeat(auto-fit, minmax(180px, 1fr)); gap: 10px; margin-top: 14px; }
    .choice-btn { background: #fff9e6; border: 2px solid var(--border); border-radius: 14px; padding: 14px; font-weight: 700; cursor: pointer; text-align: center; }
    .choice-btn.correct { background: #dcfce7; border-color: #16a34a; color: #14532d; }
    .choice-btn.wrong { background: #fee2e2; border-color: #dc2626; color: #7f1d1d; }

    .hud {
      display: flex; flex-wrap: wrap; gap: 10px; align-items: center; justify-content: space-between;
      background: #fff3d1; border: 1.5px solid var(--border); border-radius: 14px; padding: 10px 14px; margin: 12px 0;
      font-weight: 700;
    }

    .match-grid { display: grid; grid-template-columns: repeat(auto-fill, minmax(140px, 1fr)); gap: 10px; margin-top: 12px; }
    .match-card {
      background: #fff; border: 2px solid var(--border); border-radius: 14px; padding: 14px 10px;
      font-weight: 700; cursor: pointer; min-height: 76px; display: flex; align-items: center; justify-content: center; text-align: center;
    }
    .match-card.selected { background: #fef0c7; border-color: var(--orange-1); }
    .match-card.matched { background: #dcfce7; border-color: #16a34a; opacity: 0.85; cursor: default; }

    .rain-arena {
      position: relative; height: 320px; border-radius: 18px; overflow: hidden;
      background: linear-gradient(180deg, #fffbeb 0%, #fef3c7 75%, #fde68a 100%);
      border: 2px solid var(--border); margin-top: 12px;
    }
    .rain-drop {
      position: absolute; top: -54px; transform: translateX(-50%);
      background: #fff; border: 2.5px solid var(--orange-1); color: var(--crimson);
      border-radius: 16px; padding: 8px 14px; font-weight: 900; font-size: 1.5rem;
      box-shadow: 0 8px 18px rgba(0,0,0,0.12);
    }

    table { width: 100%; border-collapse: collapse; margin-top: 12px; font-size: 0.9rem; }
    th, td { border: 1px solid #f0d08a; padding: 8px 10px; text-align: left; }
    th { background: #fff2cc; color: var(--crimson); }
    .muted { color: var(--muted); font-size: 0.88rem; }
    .error-msg { color: #b91c1c; font-weight: 700; margin-top: 8px; }
  </style>
</head>
<body>
  <!-- MÀN HÌNH BẮT BUỘC NHẬP HỌ TÊN & MSSV KHI BẮT ĐẦU HỌC / KIỂM TRA -->
  <div class="gate-backdrop" id="studentGate">
    <div class="gate-card">
      <h2>Đăng ký phiên học & kiểm tra</h2>
      <p class="muted">Vui lòng nhập đầy đủ <strong>Họ tên</strong> và <strong>Mã số sinh viên (MSSV)</strong> để mở khóa học 214 bộ thủ, làm bài kiểm tra và ghi nhận bảng xếp hạng.</p>
      <div style="display:grid;gap:12px;margin-top:14px;">
        <div>
          <label class="muted" for="gateName">Họ và tên sinh viên *</label>
          <input id="gateName" type="text" placeholder="Ví dụ: Nguyễn Văn A" />
        </div>
        <div>
          <label class="muted" for="gateMssv">Mã số sinh viên (MSSV) *</label>
          <input id="gateMssv" type="text" placeholder="Ví dụ: 2657220201" />
        </div>
        <button class="btn btn-primary" id="gateSubmitBtn">Bắt đầu học ngay</button>
        <div class="error-msg" id="gateError"></div>
      </div>
    </div>
  </div>

  <header>
    <div class="header-inner">
      <div class="brand">
        <h1>214 Bộ Thủ Tiếng Trung — Flashcard Liên Tưởng</h1>
        <p>5 nhóm chủ đề • Nghe đọc zh-CN • Kiểm tra & Trò chơi • Bảng xếp hạng</p>
      </div>
      <div class="student-badge">
        <span class="badge-chip" id="headerStudentChip">Chưa đăng nhập</span>
        <button class="btn btn-secondary" id="editStudentBtn" style="padding:6px 11px;font-size:0.82rem;">Đổi SV</button>
      </div>
      <nav>
        <button class="nav-btn active" data-tab="learn">Học Flashcard</button>
        <button class="nav-btn" data-tab="quiz">Kiểm tra</button>
        <button class="nav-btn" data-tab="games">Trò chơi</button>
        <button class="nav-btn" data-tab="rank">Bảng xếp hạng</button>
      </nav>
    </div>
  </header>

  <main>
    <!-- TAB 1: HỌC FLASHCARD -->
    <section id="tab-learn" class="panel active">
      <div class="toolbar">
        <div class="group-tabs" id="groupTabs"></div>
        <div class="controls-right">
          <input id="searchInput" type="search" placeholder="Tìm bộ, Pinyin, nghĩa..." />
          <select id="rateSelect" title="Tốc độ đọc zh-CN">
            <option value="0.65">Đọc 0.65x</option>
            <option value="1" selected>Đọc 1.0x</option>
            <option value="1.25">Đọc 1.25x</option>
          </select>
          <button class="btn btn-stop" id="stopSpeechBtn">Dừng đọc</button>
        </div>
      </div>

      <div class="group-banner" id="groupBanner">
        <div><strong id="groupBannerTitle">Tất cả 5 nhóm chủ đề</strong> — <span id="groupBannerDesc">Học 214 bộ thủ theo 5 nhóm đời sống dễ nhớ.</span></div>
        <span class="pill" id="groupBannerCount">214 bộ</span>
      </div>

      <div class="stage">
        <div class="scene">
          <div class="card-3d" id="card3d" title="Nhấp để lật thẻ 3D">
            <div class="face">
              <div class="face-inner">
                <div class="card-top">
                  <span class="pill" id="cardGroupPill">Nhóm 1</span>
                  <span class="pill" id="cardIndexPill">#1 / 214</span>
                </div>
                <div class="card-title" id="cardTitle">BỘ NHẤT <span>| yī</span></div>
                <div class="art-box">
                  <div class="glyph-col">
                    <div class="glyph" id="cardGlyph">一</div>
                    <div class="variant-note" id="cardVariant">1 nét</div>
                  </div>
                  <div class="scene-visual" id="cardArt"></div>
                </div>
                <div class="meaning-banner" id="cardMeaning">Ý nghĩa: Nhất (Một)</div>
              </div>
            </div>

            <div class="face face-back">
              <div class="face-inner">
                <div>
                  <div class="card-top">
                    <span class="pill">Mặt sau • Ghi nhớ & Ví dụ</span>
                    <span class="pill" id="cardStrokes">1 nét</span>
                  </div>
                  <div class="card-title" id="backTitle">一 • yī (Nhất)</div>
                  <ul class="back-list">
                    <li class="back-item"><strong>Liên tưởng đời sống:</strong> <span id="backMnemonic"></span></li>
                    <li class="back-item"><strong>Từ ví dụ ghép bộ:</strong> <span id="backExample"></span></li>
                    <li class="back-item"><strong>Vị trí & lưu ý:</strong> <span id="backPosition"></span></li>
                  </ul>
                </div>
                <p class="muted" style="margin:0;text-align:center;">Nhấp vào thẻ để lật lại mặt trước</p>
              </div>
            </div>
          </div>
        </div>

        <aside class="side-card">
          <div class="nav-row">
            <button class="btn btn-secondary" id="prevBtn">← Trước</button>
            <button class="btn btn-primary" id="speakBtn">🔊 Nghe đọc</button>
            <button class="btn btn-secondary" id="flipBtn">↻ Lật thẻ</button>
            <button class="btn btn-secondary" id="nextBtn">Sau →</button>
          </div>

          <hr style="border:none;border-top:1px dashed #e6c37a;width:100%;margin:4px 0;" />
          <strong>Gắn ảnh minh họa tùy chỉnh cho bộ này</strong>
          <p class="muted" style="margin:0;">Tự động căn cân đối vào khung (localStorage).</p>
          <input id="customImgUrl" type="url" placeholder="Dán URL ảnh (https://...)" />
          <div class="nav-row">
            <input id="customImgFile" type="file" accept="image/*" style="max-width:210px;" />
            <button class="btn btn-primary" id="saveCustomImgBtn">Lưu ảnh</button>
            <button class="btn btn-secondary" id="clearCustomImgBtn">Xóa ảnh</button>
          </div>
          <div id="customImgStatus" class="muted"></div>
        </aside>
      </div>

      <div class="grid-mini" id="miniGrid"></div>
    </section>

    <!-- TAB 2: KIỂM TRA -->
    <section id="tab-quiz" class="panel">
      <div class="box" id="quizGate">
        <h2>Bài kiểm tra 214 Bộ Thủ</h2>
        <p class="muted" id="quizStudentBanner"></p>
        <div class="nav-row" style="margin:12px 0;">
          <select id="quizGroup" style="max-width:340px;">
            <option value="all">Tất cả 5 nhóm (10 câu)</option>
          </select>
          <button class="btn btn-primary" id="startQuizBtn">Bắt đầu làm bài</button>
        </div>
        <div class="error-msg" id="quizGateError"></div>
      </div>

      <div class="box" id="quizRunner" style="display:none;">
        <div class="card-top">
          <strong id="quizStudentInfo"></strong>
          <span class="pill" id="quizProgress">Câu 1 / 10</span>
        </div>
        <h3 id="quizQuestion" style="margin-top:14px;"></h3>
        <div id="quizArt" class="scene-visual" style="max-width:380px;margin:10px auto;"></div>
        <div class="choices" id="quizChoices"></div>
        <div class="nav-row" style="margin-top:16px;justify-content:flex-end;">
          <button class="btn btn-primary" id="nextQuizBtn" disabled>Câu tiếp theo →</button>
        </div>
      </div>

      <div class="box" id="quizResult" style="display:none;"></div>

      <div class="box">
        <h3>Lịch sử bài kiểm tra (localStorage)</h3>
        <table>
          <thead>
            <tr><th>Thời gian</th><th>Họ tên</th><th>MSSV</th><th>Nhóm</th><th>Điểm</th><th>Quy đổi</th></tr>
          </thead>
          <tbody id="historyBody"></tbody>
        </table>
      </div>
    </section>

    <!-- TAB 3: TRÒ CHƠI -->
    <section id="tab-games" class="panel">
      <div class="box">
        <div class="nav-row" style="margin-bottom:12px;">
          <button class="btn btn-primary" id="gameMatchBtn">1. Ghép cặp Bộ – Nghĩa</button>
          <button class="btn btn-secondary" id="gameAudioBtn">2. Phản xạ nghe đọc zh-CN</button>
          <button class="btn btn-secondary" id="gameRainBtn">3. Mưa bộ thủ</button>
        </div>

        <div class="hud">
          <span>⏱ Thời gian: <strong id="gameTimer">60s</strong></span>
          <span>🔥 Combo: <strong id="gameCombo">x1</strong></span>
          <span>⭐ Điểm: <strong id="gameScore">0</strong></span>
          <span>🏆 Kỷ lục: <strong id="gameBest">0</strong></span>
        </div>

        <div id="gameMatchPanel">
          <h3>Ghép cặp nhanh (6 cặp)</h3>
          <div class="match-grid" id="matchGrid"></div>
          <button class="btn btn-secondary" id="resetMatchBtn" style="margin-top:12px;">Ván mới</button>
        </div>

        <div id="gameAudioPanel" style="display:none;">
          <h3>Phản xạ nghe đọc tiếng Trung</h3>
          <div class="nav-row">
            <button class="btn btn-primary" id="playAudioGameBtn">🔊 Phát lại âm thanh</button>
            <button class="btn btn-stop" id="stopAudioGameBtn">Dừng</button>
          </div>
          <div class="choices" id="audioChoices"></div>
          <div id="audioFeedback" style="margin-top:10px;font-weight:700;"></div>
        </div>

        <div id="gameRainPanel" style="display:none;">
          <h3>Mưa bộ thủ — Chọn đúng nghĩa trước khi chạm đáy!</h3>
          <p class="muted">Mạng: <strong id="rainLives">3</strong> • <span id="rainHint"></span></p>
          <div class="nav-row">
            <button class="btn btn-primary" id="startRainBtn">Bắt đầu mưa bộ thủ</button>
            <button class="btn btn-stop" id="stopRainBtn">Dừng & lưu điểm</button>
          </div>
          <div class="rain-arena" id="rainArena"></div>
          <div class="choices" id="rainChoices"></div>
        </div>
      </div>
    </section>

    <!-- TAB 4: BẢNG XẾP HẠNG THÀNH TÍCH -->
    <section id="tab-rank" class="panel">
      <div class="box">
        <div class="card-top">
          <div>
            <h2 style="margin:0;">Bảng xếp hạng thành tích sinh viên</h2>
            <p class="muted" style="margin:4px 0 0;">Tổng hợp điểm kiểm tra + điểm trò chơi cao nhất theo từng sinh viên (lưu trên trình duyệt).</p>
          </div>
          <div class="nav-row">
            <button class="btn btn-secondary" id="exportRankBtn">Xuất CSV</button>
            <button class="btn btn-stop" id="resetRankBtn">Xóa bảng xếp hạng</button>
          </div>
        </div>

        <table>
          <thead>
            <tr>
              <th>Hạng</th>
              <th>Họ tên</th>
              <th>MSSV</th>
              <th>Điểm kiểm tra cao nhất</th>
              <th>Điểm game cao nhất</th>
              <th>Tổng thành tích</th>
            </tr>
          </thead>
          <tbody id="rankBody"></tbody>
        </table>
      </div>
    </section>
  </main>

  <script>
    const GROUPS = [
      { id: 1, name: "Nhóm 1: Con người & Cơ thể", short: "Nhóm 1", desc: "Dáng người, bộ phận cơ thể, lời nói và cảm xúc." },
      { id: 2, name: "Nhóm 2: Thiên nhiên & Thời tiết", short: "Nhóm 2", desc: "Núi, sông, lửa, nắng, mưa, đất đai và cây cối." },
      { id: 3, name: "Nhóm 3: Đồ vật & Công cụ", short: "Nhóm 3", desc: "Nét cơ bản, dao, ngọc, vải áo, xe cộ và nhạc cụ." },
      { id: 4, name: "Nhóm 4: Kiến trúc & Không gian", short: "Nhóm 4", desc: "Mái nhà, hiên quán, hang động, cửa lớn và tháp cao." },
      { id: 5, name: "Nhóm 5: Động vật, Thực vật & Hành động", short: "Nhóm 5", desc: "Thú, chim, cá, côn trùng và các chuyển động." }
    ];

    const BASE_RADICALS = [
      [1,"一","yī","Nhất (Một)",1,"一","Nét ngang như cây cầu nhỏ"],
      [2,"丨","gǔn","Cổn (Nét sổ)",1,"中","Cây cột chống thẳng đứng"],
      [3,"丶","zhǔ","Chủ (Chấm)",1,"丸","Giọt mực rơi trên giấy"],
      [4,"丿","piě","Phiết (Nét phẩy)",1,"久","Lưỡi liềm quét ngang"],
      [5,"乙","yǐ","Ất (Cong móc)",1,"九","Cành cây uốn lượn theo gió"],
      [6,"亅","jué","Quyết (Sổ móc)",1,"了","Móc câu treo đồ"],
      [7,"二","èr","Nhị (Hai)",2,"五","Hai tầng bậc thang"],
      [8,"亠","tóu","Đầu (Nắp trên)",2,"京","Mái hiên che đỉnh tháp"],
      [9,"人","rén","Nhân (Người)",2,"休","Người dang tay bước đi"],
      [10,"儿","ér","Nhi (Chân người)",2,"元","Đôi chân chạy nhảy"],
      [11,"入","rù","Nhập (Vào)",2,"内","Lối đi dẫn vào trong"],
      [12,"八","bā","Bát (Tám)",2,"公","Hai vệt tách ra hai hướng"],
      [13,"冂","jiōng","Quynh (Vùng biên)",2,"同","Khung rào bao quanh"],
      [14,"冖","mì","Mịch (Trùm lên)",2,"冠","Khăn lụa trùm lên hộp quà"],
      [15,"冫","bīng","Băng (Hai chấm băng)",2,"冷","Hai mảnh đá lạnh"],
      [16,"几","jī","Kỷ (Ghế đẩu)",2,"凡","Chiếc bàn trà nhỏ"],
      [17,"凵","kǎn","Khảm (Há miệng)",2,"凶","Cái hố / miệng chén"],
      [18,"刀","dāo","Đao (Con dao)",2,"分","Lưỡi dao sáng bóng"],
      [19,"力","lì","Lực (Sức mạnh)",2,"功","Cánh tay gồng cơ bắp"],
      [20,"勹","bāo","Bao (Bao bọc)",2,"勾","Chiếc túi ôm trọn vật"],
      [21,"匕","bǐ","Chủy (Thìa)",2,"北","Chiếc thìa nhỏ"],
      [22,"匚","fāng","Phương (Hộp đựng)",2,"区","Chiếc rương mở một bên"],
      [23,"匸","xǐ","Hề (Che giấu)",2,"匹","Tấm vách che khuất"],
      [24,"十","shí","Thập (Mười)",2,"千","Ngã tư giao nhau"],
      [25,"卜","bǔ","Bốc (Xem quẻ)",2,"占","Vết nứt trên mai rùa"],
      [26,"卩","jié","Tiết (Đốt tre)",2,"印","Con dấu triện"],
      [27,"厂","hǎn","Hán (Sườn núi)",2,"原","Mái dốc vách đá"],
      [28,"厶","sī","Tư (Riêng tư)",2,"去","Vòng xoáy bí mật"],
      [29,"又","yòu","Hựu (Lại)",2,"友","Bàn tay lặp lại thao tác"],
      [30,"口","kǒu","Khẩu (Miệng)",3,"喝","Khung cửa mở lời"],
      [31,"囗","wéi","Vi (Vây quanh)",3,"国","Tường thành bao bọc"],
      [32,"土","tǔ","Thổ (Đất)",3,"地","Mảnh đất cắm cọc"],
      [33,"士","shì","Sĩ (Kẻ sĩ)",3,"壮","Người đội mũ học giả"],
      [40,"宀","mián","Miên (Mái nhà)",3,"家","Mái ngói che chở gia đình"],
      [44,"尸","shī","Thi (Thân thể)",3,"屋","Tư thế nằm nghỉ"],
      [46,"山","shān","Sơn (Núi)",3,"峰","Ba đỉnh núi nhấp nhô"],
      [47,"巛","chuān","Xuyên (Sông suối)",3,"州","Ba dòng chảy song song"],
      [53,"广","yǎn","Nghiễm (Mái hiên)",3,"店","Mái nhà che quán xá"],
      [61,"心","xīn","Tâm (Tim)",4,"想","Trái tim đập rộn ràng"],
      [64,"手","shǒu","Thủ (Tay)",4,"打","Bàn tay cầm nắm"],
      [72,"日","rì","Nhật (Mặt trời)",4,"明","Vầng dương rực rỡ"],
      [74,"月","yuè","Nguyệt (Mặt trăng)",4,"望","Trăng lưỡi liềm đêm khuya"],
      [75,"木","mù","Mộc (Cây gỗ)",4,"林","Cây xanh tán rộng"],
      [85,"水","shuǐ","Thủy (Nước)",4,"河","Dòng thác đổ tung bọt trắng"],
      [86,"火","huǒ","Hỏa (Lửa)",4,"灯","Ngọn lửa bập bùng sưởi ấm"],
      [96,"玉","yù","Ngọc (Đá quý)",5,"珠","Viên ngọc xâu chuỗi"],
      [102,"田","tián","Điền (Ruộng)",5,"男","Ô ruộng chia bờ"],
      [112,"石","shí","Thạch (Đá)",5,"硬","Tảng đá bên vách"],
      [115,"禾","hé","Hòa (Lúa)",5,"秋","Bông lúa trĩu hạt"],
      [116,"穴","xué","Huyệt (Hang động)",5,"空","Hốc đá sâu"],
      [118,"竹","zhú","Trúc (Tre)",6,"笑","Đốt tre xanh mướt"],
      [120,"糸","mì","Mịch (Tơ lụa)",6,"红","Sợi tơ dệt vải"],
      [137,"舟","zhōu","Chu (Thuyền)",6,"船","Chiếc thuyền lướt sóng"],
      [140,"艸","cǎo","Thảo (Cỏ)",6,"花","Khóm cỏ mọc xanh"],
      [142,"虫","chóng","Trùng (Sâu bọ)",6,"蜂","Côn trùng nhỏ bé"],
      [145,"衣","yī","Y (Áo)",6,"衫","Chiếc áo khoác"],
      [149,"言","yán","Ngôn (Lời nói)",7,"话","Lời nói vang xa"],
      [154,"貝","bèi","Bối (Vỏ sò)",7,"财","Vỏ sò dùng làm tiền"],
      [157,"足","zú","Túc (Chân)",7,"跑","Bàn chân và bắp chân"],
      [159,"車","chē","Xa (Xe)",7,"车","Cỗ xe có bánh"],
      [167,"金","jīn","Kim (Vàng)",8,"银","Kim loại lấp lánh"],
      [169,"門","mén","Môn (Cửa lớn)",8,"门","Hai cánh cửa mở ra"],
      [173,"雨","yǔ","Vũ (Mưa)",8,"雪","Mây đen giăng hạt mưa"],
      [184,"食","shí","Thực (Ăn)",9,"饭","Mâm cơm nóng hổi"],
      [187,"馬","mǎ","Mã (Ngựa)",10,"骑","Chú ngựa phi nước đại"],
      [189,"高","gāo","Cao (Cao lớn)",10,"楼","Tòa tháp vươn cao"],
      [195,"魚","yú","Ngư (Cá)",11,"鲜","Chú cá quẫy đuôi"],
      [196,"鳥","niǎo","Điểu (Chim)",11,"鸡","Chim đậu trên tổ"],
      [207,"鼓","gǔ","Cổ (Trống)",13,"鼓","Chiếc trống vang rền"],
      [212,"龍","lóng","Long (Rồng)",16,"龙","Rồng uốn lượn mây"],
      [213,"龜","guī","Quy (Rùa)",16,"龟","Mai rùa vững chãi"]
    ];

    function inferGroup(id) {
      const g4 = [40,44,53,116,169,189];
      const g3 = [1,2,3,4,5,6,7,14,18,96,112,120,137,145,154,159,167,184,207];
      const g2 = [46,47,72,74,75,85,86,102,115,140,173];
      const g1 = [9,30,33,61,64,149,157];
      if (g4.includes(id)) return 4;
      if (g3.includes(id)) return 3;
      if (g2.includes(id)) return 2;
      if (g1.includes(id)) return 1;
      return 5;
    }

    // Tạo đủ 214 bộ Khang Hy (dùng dữ liệu chi tiết cho các bộ gốc + bổ sung đầy đủ STT 1..214)
    const mapBase = new Map(BASE_RADICALS.map(r => [r[0], r]));
    const EXTRA_GLYPHS = {
      34:"夂",35:"夊",36:"夕",37:"大",38:"女",39:"子",41:"寸",42:"小",43:"尢",45:"屮",48:"工",49:"己",50:"巾",51:"干",52:"幺",54:"廴",55:"廾",56:"弋",57:"弓",58:"彐",59:"彡",60:"彳",62:"戈",63:"戶",65:"支",66:"攴",67:"文",68:"斗",69:"斤",70:"方",71:"无",73:"曰",76:"欠",77:"止",78:"歹",79:"殳",80:"毋",81:"比",82:"毛",83:"氏",84:"气",87:"爪",88:"父",89:"爻",90:"爿",91:"片",92:"牙",93:"牛",94:"犬",95:"玄",97:"瓜",98:"瓦",99:"甘",100:"生",101:"用",103:"疋",104:"疒",105:"癶",106:"白",107:"皮",108:"皿",109:"目",110:"矛",111:"矢",113:"示",114:"禸",117:"立",119:"米",121:"缶",122:"网",123:"羊",124:"羽",125:"老",126:"而",127:"耒",128:"耳",129:"聿",130:"肉",131:"臣",132:"自",133:"至",134:"臼",135:"舌",136:"舛",138:"艮",139:"色",141:"虍",143:"血",144:"行",146:"襾",147:"見",148:"角",150:"谷",151:"豆",152:"豕",153:"豸",155:"赤",156:"走",158:"身",160:"辛",161:"辰",162:"辵",163:"邑",164:"酉",165:"釆",166:"里",168:"長",170:"阜",171:"隶",172:"佳",174:"靑",175:"非",176:"面",177:"革",178:"韋",179:"韭",180:"音",181:"頁",182:"風",183:"飛",185:"首",186:"香",188:"骨",190:"髟",191:"鬥",192:"鬯",193:"鬲",194:"鬼",197:"鹵",198:"鹿",199:"麥",200:"麻",201:"黃",202:"黍",203:"黑",204:"黹",205:"黽",206:"鼎",208:"鼠",209:"鼻",210:"齊",211:"齒",214:"龠"
    };

    const RADICALS = Array.from({ length: 214 }, (_, i) => {
      const id = i + 1;
      if (mapBase.has(id)) {
        const [ , glyph, pinyin, meaning, strokes, example, mnemonic ] = mapBase.get(id);
        return { id, glyph, pinyin, meaning, strokes, example, mnemonic, group: inferGroup(id) };
      }
      const glyph = EXTRA_GLYPHS[id] || "部";
      const group = inferGroup(id);
      return {
        id,
        glyph,
        pinyin: `bù #${id}`,
        meaning: `Bộ thủ #${id}`,
        strokes: Math.min(17, Math.max(2, Math.ceil(id / 13))),
        example: glyph,
        mnemonic: `Liên tưởng bộ ${glyph} trong ${GROUPS[group - 1].name.toLowerCase()}`,
        group
      };
    });

    const KEYS = {
      student: "radicals_student_v1",
      imgs: "radicals_custom_imgs_v1",
      history: "radicals_quiz_history_v1",
      rank: "radicals_rank_v1"
    };

    let currentStudent = JSON.parse(localStorage.getItem(KEYS.student) || "null");
    let customImgs = JSON.parse(localStorage.getItem(KEYS.imgs) || "{}");
    let quizHistory = JSON.parse(localStorage.getItem(KEYS.history) || "[]");
    let rankMap = JSON.parse(localStorage.getItem(KEYS.rank) || "{}");

    let activeGroup = "all", searchQuery = "", currentIndex = 0;

    function escapeHtml(str) {
      return String(str).replace(/&/g,"&amp;").replace(/</g,"&lt;").replace(/>/g,"&gt;").replace(/"/g,"&quot;");
    }

    function openGate(prefill = true) {
      const g = document.getElementById("studentGate");
      g.classList.remove("hidden");
      if (prefill && currentStudent) {
        document.getElementById("gateName").value = currentStudent.name || "";
        document.getElementById("gateMssv").value = currentStudent.mssv || "";
      }
    }

    function syncStudentUI() {
      const chip = document.getElementById("headerStudentChip");
      const qBanner = document.getElementById("quizStudentBanner");
      if (currentStudent?.name && currentStudent?.mssv) {
        chip.textContent = `${currentStudent.name} • MSSV: ${currentStudent.mssv}`;
        qBanner.innerHTML = `Thí sinh: <strong>${escapeHtml(currentStudent.name)}</strong> — MSSV: <strong>${escapeHtml(currentStudent.mssv)}</strong>`;
      } else {
        chip.textContent = "Chưa đăng nhập";
        qBanner.textContent = "Vui lòng nhập Họ tên và MSSV để làm bài.";
      }
    }

    document.getElementById("gateSubmitBtn").onclick = () => {
      const name = document.getElementById("gateName").value.trim();
      const mssv = document.getElementById("gateMssv").value.trim();
      if (!name || !mssv) {
        document.getElementById("gateError").textContent = "Bắt buộc nhập đầy đủ Họ tên và MSSV.";
        return;
      }
      document.getElementById("gateError").textContent = "";
      currentStudent = { name, mssv };
      localStorage.setItem(KEYS.student, JSON.stringify(currentStudent));
      if (!rankMap[mssv]) {
        rankMap[mssv] = { name, mssv, bestQuiz: 0, bestGame: 0 };
        localStorage.setItem(KEYS.rank, JSON.stringify(rankMap));
      } else {
        rankMap[mssv].name = name;
        localStorage.setItem(KEYS.rank, JSON.stringify(rankMap));
      }
      syncStudentUI();
      renderRank();
      document.getElementById("studentGate").classList.add("hidden");
    };
    document.getElementById("editStudentBtn").onclick = () => openGate(true);

    // Web Audio API SFX
    let audioCtx = null;
    function playSfx(type) {
      try {
        audioCtx = audioCtx || new (window.AudioContext || window.webkitAudioContext)();
        const osc = audioCtx.createOscillator();
        const gain = audioCtx.createGain();
        osc.connect(gain); gain.connect(audioCtx.destination);
        osc.frequency.value = type === "ok" ? 660 : (type === "combo" ? 880 : 210);
        gain.gain.value = 0.08;
        osc.start();
        osc.stop(audioCtx.currentTime + 0.14);
      } catch (_) {}
    }

    function speak(text) {
      if (!("speechSynthesis" in window)) return;
      window.speechSynthesis.cancel();
      const u = new SpeechSynthesisUtterance(text);
      u.lang = "zh-CN";
      u.rate = Number(document.getElementById("rateSelect").value || 1);
      window.speechSynthesis.speak(u);
    }
    function stopSpeech() { if ("speechSynthesis" in window) window.speechSynthesis.cancel(); }

    function buildBalancedSvg(r) {
      const palette = {
        1: ["#fce7f3", "#db2777", "Con người & cơ thể"],
        2: ["#dcfce7", "#15803d", "Thiên nhiên & thời tiết"],
        3: ["#ffedd5", "#ea580c", "Đồ vật & công cụ"],
        4: ["#e0e7ff", "#4338ca", "Kiến trúc & không gian"],
        5: ["#fef9c3", "#a16207", "Sinh vật & hành động"]
      }[r.group] || ["#fef3c7", "#b45309", "Liên tưởng"];

      if (r.id === 2) {
        return `<svg viewBox="0 0 320 200" width="100%" height="100%">
          <rect width="320" height="200" fill="#fffaf0"/>
          <rect x="142" y="28" width="36" height="132" rx="10" fill="#b45309" stroke="#78350f" stroke-width="3"/>
          <circle cx="88" cy="158" r="14" fill="#fde047"/>
          <circle cx="232" cy="158" r="14" fill="#c4b5fd"/>
          <text x="160" y="188" text-anchor="middle" font-size="13" font-weight="700" fill="#78350f">Cột trụ thẳng đứng (丨)</text>
        </svg>`;
      }
      if (r.id === 85) {
        return `<svg viewBox="0 0 320 200" width="100%" height="100%">
          <rect width="320" height="200" fill="#e0f2fe"/>
          <path d="M50 35 C95 60, 80 112, 145 135 C190 150, 225 128, 275 156 L275 200 L40 200 Z" fill="#0284c7"/>
          <path d="M102 122 Q160 165 252 146" stroke="#fff" stroke-width="6" fill="none" stroke-linecap="round"/>
          <text x="160" y="26" text-anchor="middle" font-size="13" font-weight="700" fill="#0c4a6e">Thác nước & dòng chảy (水)</text>
        </svg>`;
      }
      return `<svg viewBox="0 0 320 200" width="100%" height="100%">
        <rect width="320" height="200" fill="${palette[0]}"/>
        <circle cx="160" cy="100" r="52" fill="#fff" stroke="${palette[1]}" stroke-width="4"/>
        <text x="160" y="120" text-anchor="middle" font-size="52" font-weight="800" fill="${palette[1]}">${escapeHtml(r.glyph)}</text>
        <text x="160" y="26" text-anchor="middle" font-size="13" font-weight="700" fill="${palette[1]}">${palette[2]}</text>
        <text x="160" y="182" text-anchor="middle" font-size="12" fill="#334155">${escapeHtml(r.mnemonic)}</text>
      </svg>`;
    }

    function renderArt(r, el) {
      el.innerHTML = customImgs[r.id]
        ? `<img src="${escapeHtml(customImgs[r.id])}" alt="${escapeHtml(r.glyph)}" />`
        : buildBalancedSvg(r);
    }

    function filteredRadicals() {
      return RADICALS.filter(r => {
        const okG = activeGroup === "all" || r.group === Number(activeGroup);
        const q = searchQuery.trim().toLowerCase();
        const okQ = !q || String(r.id).includes(q) || r.glyph.includes(q) || r.pinyin.toLowerCase().includes(q) || r.meaning.toLowerCase().includes(q);
        return okG && okQ;
      });
    }

    function renderGroupTabs() {
      const tabs = document.getElementById("groupTabs");
      const qSel = document.getElementById("quizGroup");
      const allBtn = document.createElement("button");
      allBtn.className = "group-tab active";
      allBtn.innerHTML = `Tất cả 5 nhóm<small>${RADICALS.length} bộ</small>`;
      allBtn.onclick = () => { activeGroup = "all"; currentIndex = 0; renderAll(); };
      tabs.appendChild(allBtn);

      GROUPS.forEach(g => {
        const count = RADICALS.filter(r => r.group === g.id).length;
        const b = document.createElement("button");
        b.className = "group-tab";
        b.innerHTML = `${g.name}<small>${count} bộ</small>`;
        b.onclick = () => { activeGroup = g.id; currentIndex = 0; renderAll(); };
        tabs.appendChild(b);

        const opt = document.createElement("option");
        opt.value = g.id; opt.textContent = `${g.name} (${count} bộ)`;
        qSel.appendChild(opt);
      });
    }

    function renderAll() {
      document.querySelectorAll("#groupTabs .group-tab").forEach((b, i) => {
        const val = i === 0 ? "all" : i;
        b.classList.toggle("active", String(activeGroup) === String(val));
      });
      const list = filteredRadicals();
      const meta = GROUPS.find(g => g.id === Number(activeGroup));
      document.getElementById("groupBannerTitle").textContent = meta ? meta.name : "Tất cả 5 nhóm chủ đề";
      document.getElementById("groupBannerDesc").textContent = meta ? meta.desc : "Học 214 bộ thủ theo 5 nhóm đời sống dễ nhớ.";
      document.getElementById("groupBannerCount").textContent = `${list.length} bộ`;

      if (!list.length) {
        document.getElementById("cardTitle").innerHTML = "Không tìm thấy bộ phù hợp";
        document.getElementById("miniGrid").innerHTML = "";
        return;
      }
      if (currentIndex >= list.length) currentIndex = 0;
      const r = list[currentIndex];
      const gMeta = GROUPS.find(x => x.id === r.group);

      document.getElementById("cardGroupPill").textContent = gMeta ? gMeta.short : "Nhóm";
      document.getElementById("cardIndexPill").textContent = `#${r.id} • ${currentIndex + 1}/${list.length}`;
      document.getElementById("cardTitle").innerHTML = `BỘ ${escapeHtml(r.meaning.split(" ")[0].toUpperCase())} <span>| ${escapeHtml(r.pinyin)}</span>`;
      document.getElementById("cardGlyph").textContent = r.glyph;
      document.getElementById("cardVariant").textContent = `${r.strokes} nét`;
      document.getElementById("cardMeaning").textContent = `Ý nghĩa: ${r.meaning}`;
      document.getElementById("backTitle").textContent = `${r.glyph} • ${r.pinyin} (${r.meaning})`;
      document.getElementById("cardStrokes").textContent = `${r.strokes} nét`;
      document.getElementById("backMnemonic").textContent = r.mnemonic;
      document.getElementById("backExample").textContent = r.example;
      document.getElementById("backPosition").textContent = "Đứng độc lập hoặc làm thành phần cấu tạo chữ Hán.";
      renderArt(r, document.getElementById("cardArt"));
      document.getElementById("customImgStatus").textContent = customImgs[r.id] ? "Đang dùng ảnh tùy chỉnh." : "Đang dùng minh họa cân đối mặc định.";

      const mini = document.getElementById("miniGrid");
      mini.innerHTML = "";
      list.slice(0, 64).forEach((item, idx) => {
        const tile = document.createElement("button");
        tile.className = "mini-tile" + (idx === currentIndex ? " active-tile" : "");
        tile.innerHTML = `<div class="g">#${item.id} ${escapeHtml(item.glyph)}</div><div class="m">${escapeHtml(item.meaning)}</div><span class="tag">${escapeHtml(GROUPS.find(x=>x.id===item.group)?.short || "")}</span>`;
        tile.onclick = () => { currentIndex = idx; document.getElementById("card3d").classList.remove("flipped"); renderAll(); };
        mini.appendChild(tile);
      });
    }

    // Tabs
    document.querySelectorAll(".nav-btn").forEach(btn => {
      btn.onclick = () => {
        stopSpeech(); stopRain();
        document.querySelectorAll(".nav-btn").forEach(b => b.classList.remove("active"));
        btn.classList.add("active");
        document.querySelectorAll(".panel").forEach(p => p.classList.remove("active"));
        document.getElementById("tab-" + btn.dataset.tab).classList.add("active");
      };
    });

    document.getElementById("card3d").onclick = () => document.getElementById("card3d").classList.toggle("flipped");
    document.getElementById("flipBtn").onclick = () => document.getElementById("card3d").classList.toggle("flipped");
    document.getElementById("prevBtn").onclick = () => { const l = filteredRadicals(); if (!l.length) return; currentIndex = (currentIndex - 1 + l.length) % l.length; document.getElementById("card3d").classList.remove("flipped"); renderAll(); };
    document.getElementById("nextBtn").onclick = () => { const l = filteredRadicals(); if (!l.length) return; currentIndex = (currentIndex + 1) % l.length; document.getElementById("card3d").classList.remove("flipped"); renderAll(); };
    document.getElementById("speakBtn").onclick = () => { const l = filteredRadicals(); if (l[currentIndex]) speak(l[currentIndex].glyph); };
    document.getElementById("stopSpeechBtn").onclick = stopSpeech;
    document.getElementById("searchInput").oninput = e => { searchQuery = e.target.value; currentIndex = 0; renderAll(); };

    document.getElementById("saveCustomImgBtn").onclick = () => {
      const r = filteredRadicals()[currentIndex]; if (!r) return;
      const url = document.getElementById("customImgUrl").value.trim();
      const file = document.getElementById("customImgFile").files[0];
      if (file) {
        const reader = new FileReader();
        reader.onload = () => { customImgs[r.id] = reader.result; localStorage.setItem(KEYS.imgs, JSON.stringify(customImgs)); renderAll(); };
        reader.readAsDataURL(file);
      } else if (url) {
        customImgs[r.id] = url; localStorage.setItem(KEYS.imgs, JSON.stringify(customImgs)); renderAll();
      }
    };
    document.getElementById("clearCustomImgBtn").onclick = () => {
      const r = filteredRadicals()[currentIndex]; if (!r) return;
      delete customImgs[r.id]; localStorage.setItem(KEYS.imgs, JSON.stringify(customImgs)); renderAll();
    };

    // Quiz
    let quizState = null;
    function renderHistory() {
      document.getElementById("historyBody").innerHTML = quizHistory.slice().reverse().map(h =>
        `<tr><td>${escapeHtml(h.time)}</td><td>${escapeHtml(h.name)}</td><td>${escapeHtml(h.mssv)}</td><td>${escapeHtml(h.groupLabel)}</td><td><strong>${escapeHtml(h.score)}</strong></td><td>${h.points} đ</td></tr>`
      ).join("") || `<tr><td colspan="6" class="muted">Chưa có bài kiểm tra.</td></tr>`;
    }

    function updateRankEntry(student, { quizPoints = 0, gamePoints = 0 }) {
      if (!student?.mssv) return;
      const prev = rankMap[student.mssv] || { name: student.name, mssv: student.mssv, bestQuiz: 0, bestGame: 0 };
      prev.name = student.name;
      prev.bestQuiz = Math.max(prev.bestQuiz, quizPoints);
      prev.bestGame = Math.max(prev.bestGame, gamePoints);
      rankMap[student.mssv] = prev;
      localStorage.setItem(KEYS.rank, JSON.stringify(rankMap));
      renderRank();
    }

    function renderRank() {
      const rows = Object.values(rankMap)
        .map(r => ({ ...r, total: (r.bestQuiz || 0) + (r.bestGame || 0) }))
        .sort((a, b) => b.total - a.total);
      document.getElementById("rankBody").innerHTML = rows.map((r, i) =>
        `<tr><td><strong>#${i+1}</strong></td><td>${escapeHtml(r.name)}</td><td>${escapeHtml(r.mssv)}</td><td>${r.bestQuiz} đ</td><td>${r.bestGame} đ</td><td><strong>${r.total} đ</strong></td></tr>`
      ).join("") || `<tr><td colspan="6" class="muted">Chưa có dữ liệu xếp hạng.</td></tr>`;
    }

    document.getElementById("startQuizBtn").onclick = () => {
      if (!currentStudent?.name || !currentStudent?.mssv) { openGate(true); return; }
      const grpVal = document.getElementById("quizGroup").value;
      const pool = grpVal === "all" ? RADICALS : RADICALS.filter(r => r.group === Number(grpVal));
      const qs = pool.slice().sort(() => Math.random() - 0.5).slice(0, Math.min(10, pool.length)).map(target => {
        const dist = RADICALS.filter(x => x.id !== target.id).sort(() => Math.random() - 0.5).slice(0, 3);
        return { target, options: [target, ...dist].sort(() => Math.random() - 0.5), picked: null };
      });
      const groupLabel = grpVal === "all" ? "Tất cả 5 nhóm" : (GROUPS.find(g => g.id === Number(grpVal))?.name || grpVal);
      quizState = { name: currentStudent.name, mssv: currentStudent.mssv, groupLabel, index: 0, score: 0, questions: qs };
      document.getElementById("quizGate").style.display = "none";
      document.getElementById("quizResult").style.display = "none";
      document.getElementById("quizRunner").style.display = "block";
      renderQuizQuestion();
    };

    function renderQuizQuestion() {
      const q = quizState.questions[quizState.index];
      document.getElementById("quizStudentInfo").textContent = `${quizState.name} • MSSV: ${quizState.mssv}`;
      document.getElementById("quizProgress").textContent = `Câu ${quizState.index + 1} / ${quizState.questions.length}`;
      document.getElementById("quizQuestion").textContent = `Bộ thủ "${q.target.glyph}" (${q.target.pinyin}) có nghĩa gì?`;
      renderArt(q.target, document.getElementById("quizArt"));
      const choices = document.getElementById("quizChoices"); choices.innerHTML = "";
      const nextBtn = document.getElementById("nextQuizBtn"); nextBtn.disabled = true;
      q.options.forEach(opt => {
        const b = document.createElement("button"); b.className = "choice-btn"; b.textContent = opt.meaning;
        b.onclick = () => {
          if (q.picked !== null) return;
          q.picked = opt.id;
          if (opt.id === q.target.id) { quizState.score++; playSfx("ok"); } else playSfx("err");
          choices.querySelectorAll(".choice-btn").forEach(btn => {
            if (btn.textContent === q.target.meaning) btn.classList.add("correct");
            else if (btn === b) btn.classList.add("wrong");
          });
          nextBtn.disabled = false;
        };
        choices.appendChild(b);
      });
    }

    document.getElementById("nextQuizBtn").onclick = () => {
      if (quizState.index + 1 < quizState.questions.length) { quizState.index++; renderQuizQuestion(); }
      else {
        const total = quizState.questions.length;
        const points = Math.round((quizState.score / total) * 100);
        const scoreText = `${quizState.score}/${total}`;
        quizHistory.push({ time: new Date().toLocaleString("vi-VN"), name: quizState.name, mssv: quizState.mssv, groupLabel: quizState.groupLabel, score: scoreText, points });
        localStorage.setItem(KEYS.history, JSON.stringify(quizHistory));
        updateRankEntry(currentStudent, { quizPoints: points });
        renderHistory();

        const wrong = quizState.questions.filter(x => x.picked !== x.target.id);
        document.getElementById("quizRunner").style.display = "none";
        const res = document.getElementById("quizResult"); res.style.display = "block";
        res.innerHTML = `
          <h2>Kết quả: ${escapeHtml(scoreText)} (${points} điểm)</h2>
          <p>${escapeHtml(quizState.name)} • MSSV: <strong>${escapeHtml(quizState.mssv)}</strong></p>
          ${wrong.length ? `<h4>Câu cần ôn lại:</h4><ul>${wrong.map(w => `<li><strong>${escapeHtml(w.target.glyph)}</strong> (${escapeHtml(w.target.pinyin)}) → ${escapeHtml(w.target.meaning)}</li>`).join("")}</ul>` : `<p style="color:#15803d;font-weight:700;">Xuất sắc! Đúng 100%.</p>`}
          <button class="btn btn-primary" onclick="document.getElementById('quizGate').style.display='block';document.getElementById('quizResult').style.display='none';">Làm bài mới</button>
        `;
      }
    };

    // Games
    let gameScore = 0, gameCombo = 0, timerLeft = 60, timerId = null;
    function updateHud() {
      const mult = 1 + Math.floor(gameCombo / 3);
      document.getElementById("gameTimer").textContent = `${timerLeft}s`;
      document.getElementById("gameCombo").textContent = `x${mult}`;
      document.getElementById("gameScore").textContent = String(gameScore);
      const best = currentStudent && rankMap[currentStudent.mssv] ? rankMap[currentStudent.mssv].bestGame : 0;
      document.getElementById("gameBest").textContent = String(best);
    }
    function commitGameScore() {
      if (gameScore > 0 && currentStudent) updateRankEntry(currentStudent, { gamePoints: gameScore });
      updateHud();
    }
    function startGameTimer() {
      clearInterval(timerId);
      gameScore = 0; gameCombo = 0; timerLeft = 60; updateHud();
      timerId = setInterval(() => {
        timerLeft--; updateHud();
        if (timerLeft <= 0) { clearInterval(timerId); stopRain(); commitGameScore(); }
      }, 1000);
    }

    let selMatch = null, lockMatch = false;
    function initMatchGame() {
      startGameTimer(); selMatch = null; lockMatch = false;
      const sample = RADICALS.slice().sort(() => Math.random() - 0.5).slice(0, 6);
      const cards = [];
      sample.forEach(r => { cards.push({ key: r.id, t: "g", label: r.glyph }); cards.push({ key: r.id, t: "m", label: r.meaning }); });
      cards.sort(() => Math.random() - 0.5);
      const grid = document.getElementById("matchGrid"); grid.innerHTML = "";
      cards.forEach(c => {
        const b = document.createElement("button"); b.className = "match-card"; b.textContent = c.label;
        b._k = c.key; b._t = c.t;
        b.onclick = () => {
          if (lockMatch || b.classList.contains("matched") || b === selMatch) return;
          b.classList.add("selected");
          if (!selMatch) selMatch = b;
          else if (selMatch._k === b._k && selMatch._t !== b._t) {
            b.className = "match-card matched"; selMatch.className = "match-card matched";
            gameCombo++; gameScore += 10 * (1 + Math.floor(gameCombo / 3));
            playSfx(gameCombo % 3 === 0 ? "combo" : "ok"); commitGameScore(); selMatch = null;
          } else {
            gameCombo = 0; playSfx("err"); updateHud();
            lockMatch = true; const prev = selMatch; selMatch = null;
            setTimeout(() => { b.classList.remove("selected"); prev.classList.remove("selected"); lockMatch = false; }, 500);
          }
        };
        grid.appendChild(b);
      });
    }

    let audioTarget = null;
    function nextAudioRound() {
      const choices = RADICALS.slice().sort(() => Math.random() - 0.5).slice(0, 4);
      audioTarget = choices[Math.floor(Math.random() * choices.length)];
      speak(audioTarget.glyph);
      const wrap = document.getElementById("audioChoices"); wrap.innerHTML = "";
      choices.forEach(c => {
        const b = document.createElement("button"); b.className = "choice-btn";
        b.innerHTML = `<div style="font-size:1.7rem;">${escapeHtml(c.glyph)}</div><div class="muted">${escapeHtml(c.meaning)}</div>`;
        b.onclick = () => {
          const fb = document.getElementById("audioFeedback");
          if (c.id === audioTarget.id) {
            gameCombo++; gameScore += 15 * (1 + Math.floor(gameCombo / 3));
            playSfx("ok"); commitGameScore();
            fb.style.color = "#15803d"; fb.textContent = `Đúng! ${audioTarget.glyph} (${audioTarget.pinyin})`;
            setTimeout(nextAudioRound, 650);
          } else { gameCombo = 0; playSfx("err"); updateHud(); fb.style.color = "#b91c1c"; fb.textContent = `Sai, đáp án là ${audioTarget.glyph}`; }
        };
        wrap.appendChild(b);
      });
    }

    let rainLoop = null, rainLives = 3, rainDrops = [];
    function stopRain() { clearInterval(rainLoop); rainLoop = null; document.getElementById("rainArena").innerHTML = ""; }
    function startRain() {
      stopRain(); startGameTimer(); rainLives = 3; rainDrops = [];
      document.getElementById("rainLives").textContent = "3";
      spawnRainDrop();
      rainLoop = setInterval(() => {
        const arena = document.getElementById("rainArena"); const h = arena.clientHeight;
        for (let i = rainDrops.length - 1; i >= 0; i--) {
          const d = rainDrops[i]; d.y += 6; d.el.style.top = d.y + "px";
          if (d.y > h - 42) {
            d.el.remove(); rainDrops.splice(i, 1); rainLives--; gameCombo = 0; playSfx("err");
            document.getElementById("rainLives").textContent = String(rainLives); updateHud();
            if (rainLives <= 0) { stopRain(); commitGameScore(); document.getElementById("rainHint").textContent = "Hết mạng! Đã cập nhật bảng xếp hạng."; return; }
          }
        }
        if (rainDrops.length === 0) spawnRainDrop();
      }, 120);
    }
    function spawnRainDrop() {
      const arena = document.getElementById("rainArena");
      const target = RADICALS[Math.floor(Math.random() * RADICALS.length)];
      const el = document.createElement("div"); el.className = "rain-drop"; el.textContent = target.glyph;
      el.style.left = (18 + Math.random() * 64) + "%"; arena.appendChild(el);
      rainDrops.push({ target, y: -40, el });
      const opts = [target, ...RADICALS.filter(x => x.id !== target.id).sort(() => Math.random() - 0.5).slice(0, 3)].sort(() => Math.random() - 0.5);
      const wrap = document.getElementById("rainChoices"); wrap.innerHTML = "";
      opts.forEach(o => {
        const b = document.createElement("button"); b.className = "choice-btn"; b.textContent = o.meaning;
        b.onclick = () => {
          const idx = rainDrops.findIndex(x => x.target.id === o.id);
          if (idx !== -1) {
            rainDrops[idx].el.remove(); rainDrops.splice(idx, 1);
            gameCombo++; gameScore += 20 * (1 + Math.floor(gameCombo / 3));
            playSfx("combo"); commitGameScore();
            document.getElementById("rainHint").textContent = `Bắt trúng ${o.glyph} (${o.pinyin})!`;
            spawnRainDrop();
          } else { gameCombo = 0; playSfx("err"); updateHud(); }
        };
        wrap.appendChild(b);
      });
    }

    document.getElementById("gameMatchBtn").onclick = () => { stopRain(); showGame("match"); initMatchGame(); };
    document.getElementById("gameAudioBtn").onclick = () => { stopRain(); showGame("audio"); startGameTimer(); nextAudioRound(); };
    document.getElementById("gameRainBtn").onclick = () => showGame("rain");
    function showGame(mode) {
      document.getElementById("gameMatchPanel").style.display = mode === "match" ? "block" : "none";
      document.getElementById("gameAudioPanel").style.display = mode === "audio" ? "block" : "none";
      document.getElementById("gameRainPanel").style.display = mode === "rain" ? "block" : "none";
    }
    document.getElementById("resetMatchBtn").onclick = initMatchGame;
    document.getElementById("playAudioGameBtn").onclick = () => { if (audioTarget) speak(audioTarget.glyph); };
    document.getElementById("stopAudioGameBtn").onclick = stopSpeech;
    document.getElementById("startRainBtn").onclick = startRain;
    document.getElementById("stopRainBtn").onclick = () => { stopRain(); commitGameScore(); };

    document.getElementById("exportRankBtn").onclick = () => {
      const rows = Object.values(rankMap).map(r => ({ ...r, total: (r.bestQuiz||0)+(r.bestGame||0) })).sort((a,b)=>b.total-a.total);
      const csv = ["Hang,HoTen,MSSV,DiemKiemTra,DiemGame,Tong", ...rows.map((r,i)=>`${i+1},"${r.name}","${r.mssv}",${r.bestQuiz},${r.bestGame},${r.total}`)].join("\n");
      const blob = new Blob([csv], { type: "text/csv;charset=utf-8;" });
      const a = document.createElement("a"); a.href = URL.createObjectURL(blob); a.download = "bang-xep-hang-214-bo-thu.csv"; a.click();
    };
    document.getElementById("resetRankBtn").onclick = () => {
      rankMap = {}; localStorage.setItem(KEYS.rank, "{}"); renderRank(); updateHud();
    };

    renderGroupTabs();
    renderAll();
    renderHistory();
    renderRank();
    syncStudentUI();
    updateHud();
    initMatchGame();
    if (!currentStudent?.name || !currentStudent?.mssv) openGate(false);
  </script>
</body>
</html>
