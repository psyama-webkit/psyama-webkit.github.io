/* PSYAMA presentation adapter. No exploit or payload execution logic. */
function psyamaIsLayout() {
    var link = document.getElementById('main-stylesheet');
    return !!link && /\/psyama\.css$/.test(link.getAttribute('href') || '');
}
function psyamaToggleAdvanced(force) {
    var opened = typeof force === 'boolean' ? force : !document.body.classList.contains('psyama-open');
    if (opened) document.body.classList.add('psyama-open');
    else document.body.classList.remove('psyama-open');
    var arrow = document.getElementById('scrollDown');
    arrow.setAttribute('aria-expanded', opened ? 'true' : 'false');
    if (opened) {
        var hdr = document.querySelector('#initial-screen header');
        if (hdr) hdr.scrollIntoView(false);
    }
}
(function () {
    var el = function(id) { return document.getElementById(id); };
    var state = el('psyama-status-text'), detail = el('psyama-status-detail'), icon = el('psyama-status-icon');
    var pkg = el('psyama-pkg-panel'), ip = el('psyama-pkg-ip'), port = el('psyama-pkg-port');
    var note = el('psyama-pkg-note');
    function updateStatus() {
        var fwText = el('PS4FW').textContent;
        var start = el('click-to-start-text').textContent;
        var chain = el('exploitChainLabel').textContent;
        var ready = typeof isPS4Console === 'function' && isPS4Console() && typeof isFirmwareSupported === 'function' && isFirmwareSupported(window.ps4Fw);
        state.textContent = fwText && fwText !== '-' ? fwText : 'Sistem kontrol ediliyor...';
        detail.textContent = (chain && chain !== '-' ? chain + ' · ' : '') + (start || '');
        icon.classList.toggle('ready', !!ready);
        icon.textContent = ready ? '✓' : '●';
        // Never imply a successful jailbreak merely because firmware is compatible.
    }
    if (typeof MutationObserver !== 'undefined') {
        var observer = new MutationObserver(updateStatus);
        ['PS4FW','click-to-start-text','exploitChainLabel'].forEach(function(id){observer.observe(el(id),{childList:true,characterData:true,subtree:true});});
    }
    updateStatus();
    el('scrollDown').setAttribute('aria-expanded','false');
    el('psyama-tools-open').onclick = function () {
        if (ui.exploitScreen.classList.contains('hidden')) {
            psyamaToggleAdvanced(true);
            note.textContent = 'Bu tarayıcıda WebKitty araçlarının bir bölümü kullanılamıyor.';
            return;
        }
        psyamaToggleAdvanced(true);
        if (typeof switchTab === 'function') switchTab('tools');
        ui.exploitScreen.scrollIntoView(true);
    };
    el('psyama-pkg-open').onclick = function () {
        pkg.hidden = !pkg.hidden;
        if (!pkg.hidden) {
            ip.value = storage.getString('psyamaPkgIp', '');
            port.value = storage.getString('psyamaPkgPort','8080');
            ip.focus();
        }
    };
    el('psyama-pkg-close').onclick = function () { pkg.hidden = true; };
    function localIPv4(value) {
        var parts = value.split('.');
        if (parts.length !== 4) return false;
        for (var i=0;i<4;i++) if (!/^\d{1,3}$/.test(parts[i]) || Number(parts[i])>255 || (parts[i].length>1 && parts[i].charAt(0)==='0')) return false;
        var a=Number(parts[0]),b=Number(parts[1]);
        return a===10 || a===127 || (a===192&&b===168) || (a===172&&b>=16&&b<=31);
    }
    el('psyama-pkg-launch').onclick = function () {
        var host = ip.value.trim(), n = port.value.trim();
        if (!localIPv4(host) || (host.indexOf('127.')===0 && !isPS4Console())) {note.textContent='PS4 cihazının geçerli yerel IPv4 adresini girin (ör. 192.168.1.100).';return;}
        if (!/^\d{1,5}$/.test(n)||Number(n)<1||Number(n)>65535) {note.textContent='Port 1–65535 arasında olmalıdır.';return;}
        storage.set('psyamaPkgIp',host); storage.set('psyamaPkgPort',n);
        // Top-level navigation, not a mixed-content XHR from GitHub Pages.
        window.location.href='http://'+host+':'+Number(n)+'/';
    };
    el('psyama-pkg-helper').onclick = function () {
        if (ui.exploitScreen.classList.contains('hidden')) {note.textContent='WebKitty bu cihazda araç panelini etkinleştirmedi. PS4 tarayıcısından açın.';return;}
        psyamaToggleAdvanced(true);
        if (typeof switchTab==='function') switchTab('tools');
        var item=el('PkgSenderTest');
        if(item) item.scrollIntoView(true);
        else {note.textContent='PKG Sender aracı bu firmware veya görünüm için listelenmedi.';}
    };
    // On non-PS4 browsers, the original start handler would set a blocked state
    // before the original engine checks the platform. Guard only the new skin.
    el('pslogo').addEventListener('click',function(event){
        if(psyamaIsLayout() && event.target===this && !el('ps-logo-container').classList.contains('hidden')) el('ps-logo-container').click();
    });
    el('ps-logo-container').addEventListener('click',function(event){
        if(psyamaIsLayout() && !isPS4Console() && !devMode) {
            event.stopImmediatePropagation();event.preventDefault();
            alert('Kırma işlemi yalnızca uyumlu PlayStation 4 tarayıcısında başlatılabilir.');
        }
    },true);
})();
