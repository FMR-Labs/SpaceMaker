# Sources de la pédale, partagées par le VST3 autonome et le board.
# Chemins calculés depuis CE fichier et normalisés (sans ".."), pour que
# deux pédales qui listent le même fichier FMR produisent la même chaîne.
get_filename_component(_FMR "${CMAKE_CURRENT_LIST_DIR}/../FMR_Library" ABSOLUTE)

list(APPEND PEDAL_SOURCES
  ${CMAKE_CURRENT_LIST_DIR}/SpaceMakerDSP.cpp
  ${CMAKE_CURRENT_LIST_DIR}/SpaceMakerGUI.cpp
  ${_FMR}/FMR_Lib/FMR_DSP_float.cpp
  ${_FMR}/FMR_Reverb/FMR_Reverb8.cpp
  ${_FMR}/FMR_Reverb/FMR_Reverb_SC.cpp
  ${_FMR}/FMR_Reverb/FMR_Reverb_Pl.cpp
  ${_FMR}/FMR_Reverb/FMR_Reverb_Sp.cpp
  ${_FMR}/FMR_Reverb/FMR_Reverb_JD.cpp
  ${_FMR}/FMR_Reverb/FMR_Reverb_JM.cpp
  ${_FMR}/FMR_Reverb/FMR_Reverb_MS.cpp
  )
