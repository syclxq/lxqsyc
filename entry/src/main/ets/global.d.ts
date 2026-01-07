declare module 'libentry.so' {
  export function startSignal(): void
  export function stopSignal(): void
  export function readChunk(): number[]
}
