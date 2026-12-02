# El theremin de luz

El proyecto de fin de semana de Troxino.com, 25 de noviembre de 2026.

Acercas la mano a una fotorresistencia y el tono baja; la alejas y sube. Un botón cambia entre un tono que se desliza y notas de una escala pentatónica. Al prender calibra 5 segundos con el LED del Nano prendido, y cada lectura va al Monitor Serie (9600).

## Materiales

- Arduino Nano (o compatible)
- Protoboard de 400 puntos
- Fotorresistencia LDR GL5528
- 1 resistencia de 10 kΩ
- 1 resistencia de 100 Ω
- Buzzer pasivo de 12 mm
- Botón de 4 pines
- Cables DuPont macho-macho

## Conexiones

| Pieza | Nano |
|---|---|
| Fotorresistencia: una pata | 5V |
| Fotorresistencia: otra pata | A0 |
| Resistencia de 10 kΩ, de A0 | GND |
| Buzzer + vía 100 Ω (− a GND) | D8 |
| Botón (el otro lado a GND) | D2 |

El LED de calibración es el de la placa (D13).

![Protoboard](protoboard.png)

## Código

[`theremin-de-luz/theremin-de-luz.ino`](theremin-de-luz/theremin-de-luz.ino). En el IDE elige *Arduino Nano*; si no sube, procesador *ATmega328P (Old Bootloader)*.

## Cómo tocarlo

Mientras el LED de la placa esté prendido, pasa la mano sobre el sensor de lejos a muy cerca y tápalo un momento. Después, mano cerca = grave, lejos = agudo, tapado = silencio. El botón cambia entre deslizar y escala.

¿Dudas? Mándanos WhatsApp al (81) 8208 3136 o escríbenos a ventas@troxino.com. Todo el material en [troxino.com](https://troxino.com).
