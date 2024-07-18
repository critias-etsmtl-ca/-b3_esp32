Installation de l'environnement Eclipse pour ESP32:

Aller sur la page Github suivante : https://github.com/espressif/idf-installer#esp-idf-tools-installer-for-windows

Dans la rubrique "Older Version", télécharger la version 2.12 Online, cela permettra d'installer ESP-IDF Tools ainsi que l'IDE Eclipse avec les Plugins Espressif déjà installé. 

Si vous possedez déjà l'Outil ESP-IDF :
 - Sélectionner "Use an existing ESP-IDF directory" puis renseigner le chemin pour accéder au dossier

Sinon:
 - selectionner "Download ESP-IDF" en renseignant ce chemin pour l'installation : "C:\esp\esp-idf"


Pour choisir entre les capteurs réel de la B3 ou les sinus simulé par l'ESP32. 
	- Il faut aller dans "project_defines.h" et selectionner le define à garder entre
		#define LSL_FOR_B3
		#define LSL_FOR_SIMULATION 
	Commenter le define que vous ne souhaitez pas selectionner. 

Pour retirer la fonctionnalité de Pull request des stream, il suffit de commenter le define 
	#define ACTIVATE_PULL_REQUEST dans le fichier "project_defines.h"


Install VS code
Search *ESP-IDF* in extension, click install
Choose version 
Choose the latest version 
Si le driver ne s'installe pas correctement:
Telecharger le driver :
https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers?tab=downloads
Esxtraire le driver dans un dossier
Aller dans gestionnaire de peripherique
Faire un clic droit sur le peripherique qui s'est mal installer et selectionner mettre a jour le pilote
Choisir mettre a jour un driver present sur le PC et naviguer vers le dossier 
Maintenant le drivers devrait fonctionner et vous devriez être capable de voir votre ESP32 dans le COM port

Dans ESP32-Device Target choisir esp32s3
Puis ESP-PROG
Build votre projet