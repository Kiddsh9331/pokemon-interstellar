# Enable LTO when making a release build. Disable by setting to 0.
# Interstellar: off. It saves only 0.3 MB, and without it a release keeps the same code shape as the
# development builds. Second-screen companions (PokeDaisy) recognise the engine by that code: with LTO
# they find 17 of the 21 addresses they look for, without it 20.
USE_LTO_ON_RELEASE ?= 0
