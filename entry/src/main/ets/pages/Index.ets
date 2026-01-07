import * as native from 'libentry.so'

@Entry
@Component
struct Index {
  private timerId: number = -1
  private latest: number = 0
  private lastLen: number = 0
  private running: boolean = false

  private start(): void {
    if (this.running) {
      return
    }
    this.running = true

    native.startSignal()

    this.timerId = setInterval((): void => {
      const data: number[] = native.readChunk()
      this.lastLen = data.length
      if (data.length > 0) {
        this.latest = data[data.length - 1]
      }
    }, 50)
  }

  private stop(): void {
    if (!this.running) {
      return
    }
    this.running = false

    if (this.timerId >= 0) {
      clearInterval(this.timerId)
      this.timerId = -1
    }

    native.stopSignal()
  }

  build() {
    Column({ space: 16 }) {
      Text('ArkUI-X Native C++ Signal Demo').fontSize(20)
      Text(`Latest: ${this.latest}`)
      Text(`Chunk size: ${this.lastLen}`)

      Row({ space: 12 }) {
        Button('Start').onClick((): void => this.start())
        Button('Stop').onClick((): void => this.stop())
      }
    }
    .width('100%')
    .height('100%')
    .padding(24)
    .justifyContent(FlexAlign.Center)
  }
}
