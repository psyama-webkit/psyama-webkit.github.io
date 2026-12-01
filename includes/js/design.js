/* Single PSYAMA layout; preserve the existing UI initialization interface. */
function setLayout(theme) {
    var styleSheet = document.getElementById('main-stylesheet');
    if (styleSheet) styleSheet.setAttribute('href', './includes/css/layouts/psyama.css');
    storage.set('theme', 'psyama');
    if (ui.initialScreen) ui.initialScreen.classList.remove('compact');
    if (ui.clickToStartText) ui.clickToStartText.textContent = (window.lang && window.lang.clickToStart) || 'Click to Start';
}
function setTheme(color) {
    var styleSheet = document.getElementById('color-stylesheet');
    if (styleSheet) styleSheet.setAttribute('href', './includes/css/colors/default.css');
    storage.set('color', 'default');
}
function loadLayout() { setLayout('psyama'); }
function loadTheme() { setTheme('default'); }
