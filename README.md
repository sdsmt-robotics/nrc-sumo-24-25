# E-Stop



## Requirements

1. Shall have a battery voltage input
2. Shall have use a raspberry pi pico (RP2040) mcu
3. Shall use JST PH connector for battery input
4. Shall have power indication LEDs
5. Shall have an xbee slot (Not currently on breadboard prototype)
6. Shall have a bootsel button (Not currently on breadboard prototype)
7. Shall have at least 4 m3 size mounting holes
8. Shall have rounded board corners
9. Shall not be larger than 100x100x30mm (64x55x30mm target size)
10. Shall have funny graphics on silkscreen
11. Shall contain team logo on silkscreen

- Remove J4, RI, SW1, and RF hardware (currently on breadboard) when creating PCB

The current plan is to make a wireless estop using some kind of module


flowchart LR
    Vin([24Vin])
    ES1[Push Estop]
    ES2[Controlled Relay]
    ESR[Push Estop]

    subgraph Robot
    direction LR
        Vin --> ES1 --> ES2 --> Vout
        WMR[Wireless Module] <--UART/SPI--> RPIR[RP2040] --> ES2
    end

    subgraph Remote
    direction LR
        3v3 --> ESR --> RPI[RP2040] <--UART/SPI--> WM[Wireless Module]
        ESR-->ES3[Controlled Relay - Shorted] --> GND
    end

    WM -.LORA/FSK.-> WMR




Top level system diagram


Electronics
BSS138
WR-TBL
SC0914
USB4500-03-0-A_REVA1
MIC5219-3P6YM5-TR
403C35D12M00000
S2B-PH-K-SLFSN
W25Q128JVSIQ
2042-1X10G00SA
Varient sel pad


