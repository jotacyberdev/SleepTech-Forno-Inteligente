# 🔥 SleepTech — Forno Inteligente

### Automação Inteligente para Processos Industriais Seguros

**SEGURANÇA • EFICIÊNCIA • SUSTENTABILIDADE**

## 📌 Sobre o projeto

A **SleepTech** é uma iniciativa voltada ao desenvolvimento de soluções de automação, monitoramento e controle térmico para fornos industriais.

O projeto Forno Inteligente busca desenvolver um sistema capaz de monitorar continuamente a temperatura de operação, identificar situações de superaquecimento e emitir alertas para prevenir falhas e contribuir para a segurança e eficiência dos processos industriais.

Este repositório documenta o desenvolvimento do protótipo eletrônico utilizando Arduino Uno R3.

## 🎯 Problema identificado

Fornos industriais podem operar continuamente e exigir acompanhamento constante para evitar situações de risco.

Entre os principais problemas estão:

- Necessidade de monitoramento constante.
- Desperdício energético.
- Riscos de superaquecimento.
- Danos aos equipamentos.
- Interrupções inesperadas dos processos industriais.

## 💡 Nossa solução

O Forno Inteligente propõe um sistema de controle térmico automatizado, dividido em quatro etapas principais:

1. **Monitoramento ativo:** leitura contínua da temperatura por sensores.
2. **Identificação de ocorrências:** reconhecimento de episódios consecutivos de superaquecimento.
3. **Interrupção preventiva:** proposta de interrupção da alimentação do forno diante de condições críticas.
4. **Retomada segura:** proposta de retorno à operação quando a temperatura atingir condições adequadas.

A lógica de alertas também contempla diferentes níveis de temperatura e sinalização sonora.

## ⚙️ Tecnologias e componentes

### Hardware
- Arduino Uno R3.
- Protoboard.
- Display LCD.
- Sensor de temperatura.
- Buzzer.
- LEDs indicadores.
- Resistores.
- Potenciômetro.
- Jumpers e conexões.

### Software
- Linguagem C/C++ para Arduino.
- Arduino IDE.
- Tinkercad Circuits.

## 🖥️ Estrutura do protótipo

O protótipo utiliza o Arduino como unidade central de processamento.

O sistema recebe informações do sensor de temperatura, processa as condições programadas e apresenta informações no display LCD, além de utilizar sinalizações sonoras e visuais.

## 📁 Organização do repositório

```text
sleeptech-forno-inteligente/
│
├── codigo/
│   └── projeto.ino
│
├── circuito/
│   ├── montagem.png
│   └── montagem.pdf
│
└── README.md
```

## 📷 Montagem eletrônica

A pasta `circuito` contém os registros visuais e a documentação da montagem do protótipo.

## 🚀 Objetivos do projeto

- Desenvolver uma solução de monitoramento térmico.
- Identificar condições anormais de temperatura.
- Implementar alertas automáticos.
- Contribuir para a prevenção de falhas.
- Evoluir o protótipo para uma solução de automação industrial.

## ⚠️ Observação técnica

Este repositório documenta um protótipo eletrônico em desenvolvimento. As funcionalidades propostas para interrupção e retomada da alimentação de fornos industriais dependem de implementação e validação específica de hardware, testes e mecanismos de segurança apropriados.

O protótipo não deve ser utilizado como sistema de proteção de um forno industrial real.

## 🏢 SleepTech

**Forno Inteligente — Automação Industrial**

Segurança, eficiência e sustentabilidade por meio da tecnologia.
