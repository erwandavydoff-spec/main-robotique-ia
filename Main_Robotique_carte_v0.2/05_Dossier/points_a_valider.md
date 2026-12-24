# Points à valider avant de commander
La carte n'est PAS déclarée prête pour la fabrication.

1. ERC et DRC dans KiCad : non exécutés. Le format des fichiers n'a jamais été ouvert par KiCad.
2. Gerber et perçages : produits par un script maison, pas par KiCad. Les vérifier dans la visionneuse du fabricant.
3. ESP32 : mesurer l'entraxe (25,4 mm prévu), le brochage et l'encombrement.
4. Impression 1:1 : bornier, C1, C2, D1, D2, C4 (pas de 2,54 mm, pattes peut-être à plier).
5. Courants réels des servos ; choix du fusible ; protection contre l'inversion (D1 + F1).
6. Soudure des grandes pistes : pas de freins thermiques, prévoir un fer puissant.
7. Servos pilotés en 3,3 V et impulsion possible sur GPIO14 au démarrage : à essayer sans mécanique.
8. Firmware jamais compilé ni essayé sur ESP32.
9. Sérigraphie : vérifier la lisibilité dans la visionneuse du fabricant.
10. Choix de la main : ce projet vise 5 servos PWM, pas l'Amazing Hand à servos série des fichiers STL.
