; FileZilla Client for Orbis-Wine.
; The Wine runtime is provided by the separately installed Orbis-Win app.
; The prefix folder must be named "filezilla".
[application]
id = filezilla
name = FileZilla
executable = C:\\Apps\\FileZilla\\filezilla.exe
working_directory = C:\\Apps\\FileZilla
prefix = filezilla
runtime = wine-wow64
architecture = pe64
graphics = gdi

[display]
desktop = 1920x1080
scaling = fit
view = desktop

[input]
preset = filezilla
mode = keyboard
mouse = touchpad
mouse_speed = 400
touchpad = mouse_left
cross = enter
circle = escape
options = escape

[runtime]
cpu = native
