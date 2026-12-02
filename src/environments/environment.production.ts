// Mesma origem da página, via proxy do nginx (/api/<módulo>): a imagem serve em qualquer máquina sem recompilar (T23, T24)
const baseUrl = `${location.origin}/api`;

export const environment = {
  production: true,
  baseUrl,
  registry_url: `${baseUrl}/registry`,
  control_url: `${baseUrl}/control`,
  juristic_url: `${baseUrl}/juristic`,
  operations_url: `${baseUrl}/operations`,
}
