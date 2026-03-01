#include <windows.h>
#include <tchar.h>
#include <io.h>
#include <stdio.h>
#include <fcntl.h>
#define TAM 200
int _tmain(int argc, TCHAR* argv[]) {
	HKEY chave = NULL;
	TCHAR chave_nome[TAM], par_nome[TAM], par_valor[TAM], chave_completa[TAM];
	int opcao;
	DWORD par_valor_inteiro;
	BOOL par_valor_binario;
	DWORD tamanho = TAM * sizeof(TCHAR);
	DWORD nValores = 0;
#ifdef UNICODE
	_setmode(_fileno(stdin), _O_WTEXT);
	_setmode(_fileno(stdout), _O_WTEXT);
	_setmode(_fileno(stderr), _O_WTEXT);
#endif

	_tprintf(TEXT("Digite o nome da chave: "));
	_fgetts(chave_nome, TAM, stdin);
	fflush(stdin);
	chave_nome[_tcslen(chave_nome) - 1] = TEXT('\0');

	_stprintf_s(chave_completa, TAM, TEXT("SOFTWARE\\AULA\\%s"), chave_nome);
	_tprintf(TEXT("Chave completa: %s\n"), chave_completa);

	if (RegOpenKey(HKEY_CURRENT_USER, chave_completa, &chave) == ERROR_SUCCESS) {
		_tprintf(TEXT("Chave %s já existe e foi aberta.\n"), chave_completa);
	} else {
		_tprintf(TEXT("Chave %s não existe e vai ser criada.\n"), chave_completa);

		if (RegCreateKey(HKEY_CURRENT_USER, chave_completa, &chave) != ERROR_SUCCESS) {
			_tprintf(TEXT("Erro ao criar a chave %s. %d\n"), chave_completa, GetLastError());
			return 1;
		}
	}

	do {
		_tprintf(TEXT("Escolha uma opção:\n"));
		_tprintf(TEXT("1 - Criar/Atualizar um valor\n"));
		_tprintf(TEXT("2 - Ler um valor\n"));
		_tprintf(TEXT("3 - Eliminar um valor\n"));
		_tprintf(TEXT("0 - Sair\n"));
		_tprintf(TEXT("\n"));
		_tprintf(TEXT("Opção: "));

		_tscanf_s(TEXT("%d"), &opcao);
		fflush(stdin);

		_gettchar();

		switch (opcao) {
			case 1:
				_tprintf(TEXT("Digite o nome do valor: "));
				_fgetts(par_nome, TAM, stdin);
				fflush(stdin);
				par_nome[_tcslen(par_nome) - 1] = TEXT('\0');

				int opcao_tipo;

				_tprintf(TEXT("Escolha um tipo (default REG_SZ:\n"));
				_tprintf(TEXT("1 - REG_BINARY\n"));
				_tprintf(TEXT("2 - REG_DWORD\n"));
				_tprintf(TEXT("3 - REG_SZ\n"));
				_tprintf(TEXT("\n"));
				_tprintf(TEXT("Opção: "));

				_tscanf_s(TEXT("%d"), &opcao_tipo);
				_gettchar();
				fflush(stdin);

				switch(opcao_tipo) {
					case 1:
						_tprintf(TEXT("Digite o valor (0 - 1): "));
						_tscanf_s(TEXT("%d"), &opcao_tipo);
						_gettchar();
						fflush(stdin);

						if (opcao_tipo > 0)
						{
							par_valor_binario = TRUE;
						}
						else
						{
							par_valor_binario = FALSE;
						}

						if (RegSetValueEx(chave, par_nome, 0, REG_BINARY, &par_valor_binario, sizeof(BOOL)) != ERROR_SUCCESS) {
							_tprintf(TEXT("Erro ao criar/atualizar o valor %s. %d\n"), par_nome, GetLastError());
						}
						else {
							_tprintf(TEXT("Valor %s criado/atualizado com sucesso.\n"), par_nome);
						}
						break;
					case 2:
						_tprintf(TEXT("Digite o valor (inteiro): "));
						_tscanf_s(TEXT("%d"), &par_valor_inteiro);
						_gettchar();

						if (RegSetValueEx(chave, par_nome, 0, REG_DWORD, &par_valor_inteiro, sizeof(DWORD)) != ERROR_SUCCESS) {
							_tprintf(TEXT("Erro ao criar/atualizar o valor %s. %d\n"), par_nome, GetLastError());
						}
						else {
							_tprintf(TEXT("Valor %s criado/atualizado com sucesso.\n"), par_nome);
						}
						break;
					case 3:
					default:
						_tprintf(TEXT("Digite o valor: "));
						_fgetts(par_valor, TAM, stdin);
						fflush(stdin);
						par_valor[_tcslen(par_valor) - 1] = TEXT('\0');

						if (RegSetValueEx(chave, par_nome, 0, REG_SZ, par_valor, (_tcslen(par_valor) + 1) * sizeof(TCHAR)) != ERROR_SUCCESS) {
							_tprintf(TEXT("Erro ao criar/atualizar o valor %s. %d\n"), par_nome, GetLastError());
						}
						else {
							_tprintf(TEXT("Valor %s criado/atualizado com sucesso.\n"), par_nome);
						}
						break;
				}
				break;
			case 2:
				_tprintf(TEXT("Digite o nome do valor: "));
				_fgetts(par_nome, TAM, stdin);
				fflush(stdin);
				par_nome[_tcslen(par_nome) - 1] = TEXT('\0');

				DWORD tipo;
				BYTE valor[1024];

				if (RegQueryValueEx(chave, par_nome, 0, &tipo, &valor, &tamanho) == ERROR_SUCCESS) {
					switch (tipo)
					{
						case REG_BINARY:
							_tprintf(TEXT("Valor do tipo REG_BINARY: %s\n"), valor[0] ? TEXT("TRUE") : TEXT("FALSE"));
							break;
						case REG_DWORD:
							_tprintf(TEXT("Valor do tipo REG_DWORD: %d\n"), *(DWORD*)valor);
							break;
						case REG_SZ:
							valor[tamanho / sizeof(TCHAR) - 1] = TEXT('\0');
							_tprintf(TEXT("Valor do tipo REG_SZ: %s\n"), (TCHAR*)valor);
							break;
					}
				}
				else {
					_tprintf(TEXT("Erro ao ler o valor %s. %d\n"), par_nome, GetLastError());
				}
				break;
			case 3:
				_tprintf(TEXT("Digite o nome do valor: "));
				_fgetts(par_nome, TAM, stdin);
				fflush(stdin);
				par_nome[_tcslen(par_nome) - 1] = TEXT('\0');

				if (RegDeleteValue(chave, par_nome) == ERROR_SUCCESS) {
					_tprintf(TEXT("Valor %s eliminado\n"), par_nome);
				}
				else {
					_tprintf(TEXT("Erro ao eliminar o valor %s. %d\n"), par_nome, GetLastError());
				}
				break;
			default:
				if (opcao != 0) {
					_tprintf(TEXT("Opção inválida. Tente novamente.\n"));
				}
				break;
		}

		RegQueryInfoKey(chave, NULL, NULL, NULL, NULL, NULL, NULL, &nValores, NULL, NULL, NULL, NULL);
		
		for (unsigned int i = 0; i < nValores; i++)
		{
			if (RegEnumValue(chave, i, par_nome, &tamanho, NULL, NULL, par_valor, &tamanho) == ERROR_SUCCESS) {
				_tprintf(TEXT("Valor %d: %s = %s\n"), i, par_nome, par_valor);
			}
		}
	} while (opcao != 0);

	if (chave != NULL) {
		RegCloseKey(chave);
	}
	return 0;
}