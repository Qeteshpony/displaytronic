# Changelog

## [1.1.0](https://github.com/Qeteshpony/displaytronic/compare/v1.0.1...v1.1.0) (2026-12-08)


### Features

* **firmware:** add some useful debugging messages ([f5a9555](https://github.com/Qeteshpony/displaytronic/commit/f5a95559d5cafdc82057827b2960dc7b11c43492))
* **firmware:** allow to read and write registers through serial ([9e6e7e8](https://github.com/Qeteshpony/displaytronic/commit/9e6e7e80de685c2f5447025594937a40ce5af5c9))
* **firmware:** make boot reason readable via register ([230807f](https://github.com/Qeteshpony/displaytronic/commit/230807fa36983c068094a696cd5f7a00257e247c))
* **firmware:** re-number registers and add fill command ([ca5d829](https://github.com/Qeteshpony/displaytronic/commit/ca5d829e86a61cf08b8ba53e1d84b1e9439a018b))


### Bug Fixes

* **firmware:** add -e flag to upload config ([684ef43](https://github.com/Qeteshpony/displaytronic/commit/684ef43ef75e7d4ff02fe89c23b34e477a6734cf))
* **firmware:** add delay to init to allow full update of the display ([22828a8](https://github.com/Qeteshpony/displaytronic/commit/22828a805bebddfe536f5f73d3a0adda378baea2))
* **firmware:** add short pause after flip ([3df2a9c](https://github.com/Qeteshpony/displaytronic/commit/3df2a9c7bbb4c29b8e9a656574a4534b79677b23))
* **firmware:** add slow blink until the display is initialized ([7843b65](https://github.com/Qeteshpony/displaytronic/commit/7843b65b6c0b3e803b08615b4d3b901033401dde))
* **firmware:** allow disabling debug on boot through variable ([e273f2b](https://github.com/Qeteshpony/displaytronic/commit/e273f2b4d0e69d44a7e717ece7cf79dfcf8e49b8))
* **firmware:** change default pulse length ([06f0ad0](https://github.com/Qeteshpony/displaytronic/commit/06f0ad03dfa116f11fb966fe5c981f2d163cce99))
* **firmware:** error- amd busy-handling ([f5843db](https://github.com/Qeteshpony/displaytronic/commit/f5843db394dfe0e3e2b331b14253d03605a15a87))
* **firmware:** keep status led off when idle ([a0b93fe](https://github.com/Qeteshpony/displaytronic/commit/a0b93fe71d5c8d61d5f36714e62c7940ce61dfd7))
* **firmware:** pin- and column assignment ([89837a7](https://github.com/Qeteshpony/displaytronic/commit/89837a7830e3d8bbb20ce0811232e654ac85f205))
* **firmware:** timer overflow behavior ([b778a4c](https://github.com/Qeteshpony/displaytronic/commit/b778a4c93e23c2706549f5bf9bc20e6a11113d46))

## [1.0.1](https://github.com/Qeteshpony/displaytronic/compare/v1.0.0...v1.0.1) (2026-11-11)


### Bug Fixes

* **pcb:** wrong part number for 2 resistors ([9722948](https://github.com/Qeteshpony/displaytronic/commit/9722948e23da16186d39c03120288686e7f75a20))

## 1.0.0 (2026-11-10)


### Features

* **firmware:** add debugging over UART ([d42d1d6](https://github.com/Qeteshpony/displaytronic/commit/d42d1d64cf81c9214dd820a91fe4b76d763d3ecf))
* **firmware:** add flipdot driver ([967017e](https://github.com/Qeteshpony/displaytronic/commit/967017ec6ec610487fccee4e81757cec2f1832d0))
* **firmware:** add watchdog ([05a6637](https://github.com/Qeteshpony/displaytronic/commit/05a66375ccd68013d24e9db8baa855eb8dae2f2b))
* **firmware:** i2c interface ([2d1449f](https://github.com/Qeteshpony/displaytronic/commit/2d1449f2643044d9899a1bcff528ac561d937caa))
* **firmware:** light control ([0a22b43](https://github.com/Qeteshpony/displaytronic/commit/0a22b433b96bafc5785d298e5330ff81d1ff8ec4))
* **firmware:** status led ([9a84e4e](https://github.com/Qeteshpony/displaytronic/commit/9a84e4e517a992f0ab90c25b8353c08e9bccb6c8))
* **firmware:** version variables ([1e22f5d](https://github.com/Qeteshpony/displaytronic/commit/1e22f5d5b68a2e35fe8b67fa83a54d46f8ed88af))
* **firmware:** voltage sensors ([f075a49](https://github.com/Qeteshpony/displaytronic/commit/f075a49cf83af12c4e1e7ecaf647c56542b67ade))
* **pcb:** add pulse length limiter ([4bc0cde](https://github.com/Qeteshpony/displaytronic/commit/4bc0cdea27e73a1a9573296e2052f03f9e7936c4))
* **pcb:** add test points for some measurements ([2fb60d9](https://github.com/Qeteshpony/displaytronic/commit/2fb60d90d1a6a19221fe2e596b67342964169248))


### Bug Fixes

* **firmware:** add line break after debug messages ([049d4a1](https://github.com/Qeteshpony/displaytronic/commit/049d4a1bdcdabd539bb84be48b84d3c564b92f33))
* **firmware:** missing check ([3f58c2e](https://github.com/Qeteshpony/displaytronic/commit/3f58c2e17abb0dd11ff050c7f13f776b6e84d881))
* **firmware:** wrong variable type ([972ce3d](https://github.com/Qeteshpony/displaytronic/commit/972ce3dc0bdc4f2c249ff911073fc927c013a0ef))
* **firmware:** wrong variable type ([5a82e2e](https://github.com/Qeteshpony/displaytronic/commit/5a82e2e93db4aff974e40ec310347f2e365a50d5))
* **pcb:** add flyback diodes to row drivers ([ad231c8](https://github.com/Qeteshpony/displaytronic/commit/ad231c836e0294169ef6a69e5529e9fcd01c4730))
* **pcb:** reduce high-side gate resistor values for faster switching ([8dd9e66](https://github.com/Qeteshpony/displaytronic/commit/8dd9e664ee31bba52ffd4d5f429f1cfb8b86b1ce))
