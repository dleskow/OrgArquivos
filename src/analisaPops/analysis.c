#include "headers/analysis.h"

/*
 * Função: merge_files
 * Visão geral: Percorre ambos os arquivos e printa sua junção
 * Entradas: (popsFile*) do arquivo Pops, (analysisField) de seu campo utilizado, (conectaPopsFile*) do arquivo conectaPops e (analysisField) de seu campo utilizado
 * Saída: --
 * Escreve em disco: --
 * Posição do cursor no arquivo requerida antes do uso: fim do header (ambos)
 * Posição do cursor no arquivo após uso: 
 *		(popsFile):        fim do arquivo
 *		(conectaPopsFile): fim do arquivo, se tudo estiver coerente --> senão, fim do 1º registro com idPoPs maior que o maior idPoPs em (popsFile)
 * Observações: ambos os arquivos devem estar ordenados pelo campo idPoPs para correto funcionamento
 */
void merge_files (popsFile* pops_file, analysisFields pops_field, conectaPopsFile* conn_file, analysisFields conn_field) {
	// Para implementação futura, se acontecesse
	if (pops_field != ID_POPS || conn_field != ID_POPS) {
		printf("Funcionalidade não implementada para campos além de idPoPs\n");
		exit(0);
	}

	// Percorre arquivos: para todo popsReg, lê todas suas conexões
	long long int pops_pos = POPS_HEADER_SIZE;
	int conn_rrn = 0;

	popsReg pops_reg = {'0', 0, -1, -1, '$', '\0', '\0'};
	conectaPopsReg conn_reg = {'0', -1, -1, -1, -1, '$'};

	bool not_removed, pops_conn;
	bool any_conn = false;

	while (pops_pos < pops_file->head.proxByteOffset) { // Enquanto não acabou popsFile
		// Lê popsReg, verifica remoção e printa
		not_removed = pops_reg_from_disk(pops_file, &pops_reg, COMPLETE);
		pops_pos += pops_reg.tamanhoRegistro;
		if (!not_removed) // Aka if removed
			continue;
		pops_conn = false; // Espera uma conexão para printar o registro

		// Lê todas suas conexões correspondentes
		while ((!not_removed || conn_reg.idPoPs <= pops_reg.idPoPs) && conn_rrn <= conn_file->head.proxRRN) { // (removido ou id <= procurado) e não acabou conectaPopsFile
			// Printa o último conectaPopsReg lido, quando cabível
			if (not_removed && conn_reg.idPoPs == pops_reg.idPoPs) {
				// Lida com verificações de existência de conexões
				if (!pops_conn) { // Havendo conexões, printa o registro
					if (!any_conn) // Existe algum registro printado
						any_conn = true;
					pops_conn = true;
					print_pops_reg(&pops_reg, POPS_MERGE);
				}

				// Printa conexão
				print_conn_reg(&conn_reg, CONN_MERGE);
			}

			// Lê o próximo conectaPopsReg somente se este já foi utilizado (ou se nunca será)
			if (conn_reg.idPoPs > pops_reg.idPoPs)
				continue;

			// Se o último registro já acabou de ser utilizado, encerra de vez a leitura das conexões
			if (conn_rrn == conn_file->head.proxRRN) {
				conn_rrn++;
				break;
			}

			// Lê próximo conectaPopsReg
			not_removed = conn_reg_from_disk(conn_file, &conn_reg);
			conn_rrn++;
		}

		// Se houve registro, quebra a linha
		if (pops_conn)
			printf("\n");
	}

	// Se não houve nenhuma conexão, printa isso
	if (!any_conn)
		printf("Registro inexistente.\n");
}

/*
 * Função: create_ordered_pops_file
 * Visão geral: Cria arquivo Pops ordenado a partir de arquivo Pops normal
 * Entradas: (popsFile*) do arquivo de entrada, (char[]) com o nome do arquivo de saída e (analysisFields*) com os critérios de ordenação
 * Saída: --
 * Escreve em disco: 2x o header, N registros
 * Posição do cursor no arquivo requerida antes do uso: -- (abre os arquivos)
 * Posição do cursor no arquivo após uso: -- (fecha os arquivos)
 * Observações: o arquivo inteiro tem que caber na RAM
 */
void create_ordered_pops_file (popsFile* file, char new_file_name[], analysisFields* order) {
	open_pops_file(file, "rb"); // Posiciona cursor no fim do cabeçalho
	popsReg** regs = (popsReg**)calloc(file->head.nroPoPs, sizeof(popsReg*));

	// Carrega registros
	int i = 0; // Registro atual
	for (long long int pos = POPS_HEADER_SIZE, current_size; pos < file->head.proxByteOffset; pos += current_size) {
		if (!regs[i])
			regs[i] = (popsReg*)malloc(sizeof(popsReg));
		// Pula o registro se removido
		bool not_removed = pops_reg_from_disk(file, regs[i], COMPLETE);
		current_size = regs[i]->tamanhoRegistro;
		if (not_removed)
			i++;
	}
	fclose(file->file);

	// Ordena registros
	sort_by_fields((void**)regs, file->head.nroPoPs, order, POPS);

	// Cria novo arquivo e salva header
	strcpy(file->name, new_file_name);
	open_pops_file(file, "wb"); // Posiciona cursor no fim do cabeçalho
	file->head.status = '0';
	file->head.topoLista = -1;
	file->head.proxByteOffset = POPS_HEADER_SIZE;
	file->head.nroRegRem = 0;
	store_pops_header(file);

	// Salva todos os registros
	for (int i = 0; i < file->head.nroPoPs; i++) {
		// Diminui tamanhos desnecessariamente grandes
		regs[i]->tamanhoRegistro = MIN_POPS_REG_SIZE + strlen(regs[i]->nomePoPs) + strlen(regs[i]->nomePais);
		// Garante corretude das variáveis não inicializadas
		regs[i]->removido = '0';
		regs[i]->encadeamentoLista = -1;
		pops_reg_to_disk(file, regs[i]);
		file->head.proxByteOffset += regs[i]->tamanhoRegistro;
		free(regs[i]);
	}

	// Salva arquivo e o fecha
	file->head.status = '1';
	store_pops_header(file);
	fclose(file->file);
	free(regs);
}

/*
 * Função: create_ordered_conn_file
 * Visão geral: Cria arquivo conectaPops ordenado a partir de arquivo conectaPops normal
 * Entradas: (conectaPopsFile*) do arquivo de entrada, (char[]) com o nome do arquivo de saída e (analysisFields*) com os critérios de ordenação
 * Saída: --
 * Escreve em disco: 2x o header, N registros
 * Posição do cursor no arquivo requerida antes do uso: -- (abre os arquivos)
 * Posição do cursor no arquivo após uso: -- (fecha os arquivos)
 * Observações: o arquivo inteiro tem que caber na RAM
 */
void create_ordered_conn_file (conectaPopsFile* file, char new_file_name[], analysisFields* order) {
	open_conn_file(file, "rb"); // Posiciona cursor no fim do cabeçalho
	// assertion...
	if (file->head.nroPares != (file->head.proxRRN - file->head.nroRegRem)) {
		printf("I was told header was correct...\n");
		exit(0);
	}
	conectaPopsReg** regs = (conectaPopsReg**)calloc(file->head.nroPares, sizeof(conectaPopsReg*));

	// Carrega registros
	int i = 0; // Registro atual
	for (int rrn = 0; rrn < file->head.proxRRN; rrn++) {
		if (!regs[i])
			regs[i] = (conectaPopsReg*)malloc(sizeof(conectaPopsReg));
		// Pula o registro se removido
		bool not_removed = conn_reg_from_disk(file, regs[i]);
		if (not_removed)
			i++;
	}
	fclose(file->file);

	// Ordena registros
	sort_by_fields((void**)regs, file->head.nroPares, order, CONN);

	// Cria novo arquivo e salva header
	strcpy(file->name, new_file_name);
	open_conn_file(file, "wb"); // Posiciona cursor no fim do cabeçalho
	file->head.status = '0';
	file->head.topoPilha = -1;
	file->head.proxRRN = file->head.nroPares;
	file->head.nroRegRem = 0;
	store_conn_header(file);

	// Salva todos os registros
	for (int i = 0; i < file->head.nroPares; i++) {
		// Garante corretude das variáveis não inicializadas
		regs[i]->removido = '0';
		regs[i]->encadeamentoPilha = -1;
		conn_reg_to_disk(file, regs[i]);
		free(regs[i]);
	}

	// Salva arquivo e o fecha
	file->head.status = '1';
	store_conn_header(file);
	fclose(file->file);
	free(regs);
}

/*
 * Função: read_analysis_field
 * Visão geral: Lê o campo selecionado pelo stdin
 * Entradas: --
 * Saída: (analysisField) correspondente ao campo lido
 * Escreve em disco: --
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: --
 */
analysisFields read_analysis_field() {
	char field[40];
	scanf("%40s", field);
	// Tomar cuidado, pois este realmente possui idPoPs como substring...
	if (strstr(field, "idPoPsConectado"))
		return ID_POPS_CONECTADO;
	if (strstr(field, "idPoPs"))
		return ID_POPS;
	if (strstr(field, "velocidade"))
		return VELOCIDADE;
	if (strstr(field, "unidadeMedida"))
		return UNIDADE_MEDIDA;
	if (strstr(field, "siglaPais"))
		return SIGLA_PAIS;
	if (strstr(field, "nomePoPs"))
		return NOME_POPS;
	if (strstr(field, "nomePais"))
		return NOME_PAIS;
	return NONE;
}

/*
 * Função: compare_fields
 * Visão geral: Compara dois registros de forma semelhante a "<", mas considerando todos os campos fornecidos
 * Entradas: (void*) dos registros a serem comparados, (dataType) do tipo de arquivo, necessário para saber o tipo dos registros, e (analysisFileds*) dos campos a serem comparados
 * Saída: (bool) --> true se reg1 < reg2
 * Escreve em disco: --
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: --
 */
bool compare_fields (void* reg1, void* reg2, dataType type, analysisFields* order) {
	int str_cmp;
	if (type == POPS) {
		popsReg* a = reg1;
		popsReg* b = reg2;
		// Loop, de forma que, se igualdade, vai para o próximo critério
		for (int i = 0; order[i] != NONE; i++) {
			switch (order[i]) {
			case ID_POPS: // Nunca é nulo
				if (a->idPoPs < b->idPoPs) return true;
				if (a->idPoPs > b->idPoPs) return false;
				break;
			case SIGLA_PAIS:
				str_cmp = strncmp(a->siglaPais, b->siglaPais, 2);
				if (str_cmp != 0 && (a->siglaPais[0] == '$' || b->siglaPais[0] == '$')) return str_cmp > 0; // Porque considera '$' antes
				if (str_cmp < 0) return true;
				if (str_cmp > 0) return false;
				break;
			case NOME_POPS:
				str_cmp = strcmp(a->nomePoPs, b->nomePoPs);
				if (str_cmp != 0 && (a->nomePoPs[0] == '\0' || b->nomePoPs[0] == '\0')) return str_cmp > 0; // Porque considera "" antes
				if (str_cmp < 0) return true;
				if (str_cmp > 0) return false;
				break;
			case NOME_PAIS:
				str_cmp = strcmp(a->nomePais, b->nomePais);
				if (str_cmp != 0 && (a->nomePais[0] == '\0' || b->nomePais[0] == '\0')) return str_cmp > 0; // Porque considera "" antes
				if (str_cmp < 0) return true;
				if (str_cmp > 0) return false;
				break;
			}
		}
		return true; // Retorno padrão se todos os campos derem empate, garantindo uma ordenação estável
	} else if (type == CONN) {
		conectaPopsReg* a = reg1;
		conectaPopsReg* b = reg2;
		// Loop, de forma que, se igualdade, vai para o próximo critério
		for (int i = 0; order[i] != NONE; i++) {
			switch (order[i]) {
			case ID_POPS: // Nunca é nulo
				if (a->idPoPs < b->idPoPs) return true;
				if (a->idPoPs > b->idPoPs) return false;
				break;
			case ID_POPS_CONECTADO: // Nunca é nulo
				if (a->idPoPsConectado < b->idPoPsConectado) return true;
				if (a->idPoPsConectado > b->idPoPsConectado) return false;
				break;
			case VELOCIDADE:
				// Porque -1 vem antes
				if (a->velocidade != b->velocidade && (a->velocidade == -1 || b->velocidade == -1)) return a->velocidade > b->velocidade;
				if (a->velocidade < b->velocidade) return true;
				if (a->velocidade > b->velocidade) return false;
				break;
			case UNIDADE_MEDIDA:
				// Porque '$' vem antes
				if (a->unidadeMedida != b->unidadeMedida && (a->unidadeMedida == '$' || b->unidadeMedida == '$')) return a->unidadeMedida > b->unidadeMedida;
				if (a->unidadeMedida < b->unidadeMedida) return true;
				if (a->unidadeMedida > b->unidadeMedida) return false;
				break;
			}
		}
		return true; // Retorno padrão se todos os campos derem empate, garantindo uma ordenação estável
	} else if (type == GRAPH) { // Só precisa ordenar por idPoPs
		Vertex* a = reg1;
		Vertex* b = reg2;
		return (a->idPoPs < b->idPoPs);
	}
}

/*
 * Função: sort_by_fields
 * Visão geral: Ordena um arquivo na RAM utilizando o método de ordenação escolhido e a ordem fornecida
 * Entradas: (void**) dos registros a serem comparados, (int) com a quantidade de registros, (analysisFileds*) dos campos a serem comparados e (dataType) do tipo de arquivo
 * Saída: --
 * Escreve em disco: --
 * Posição do cursor no arquivo requerida antes do uso: --
 * Posição do cursor no arquivo após uso: --
 */
void sort_by_fields (void** registers, int n_registers, analysisFields* order, dataType type) {
	quick_sort(registers, 0, n_registers - 1, order, type);
}

/*
 * Função: quick_sort
 * Visão geral: Ordena um array de ponteiros na RAM utilizando o Quick Sort
 * Entradas: (void**) do array, (int) com os índices inicial e final, (analysisFileds*) dos campos a serem comparados e (dataType) do tipo de arquivo
 * Saída: --
 */
void quick_sort (void** array, int begin, int end, analysisFields* order, dataType type) {
	if (begin < end) {
		int p = quick_sort_partition(array, begin, end, order, type);
		quick_sort(array, begin, p-1, order, type);
		quick_sort(array, p+1  , end, order, type);
	}
}

/*
 * Função: quick_sort_partition
 * Visão geral: Particiona o array utlizando o pivô escolhido (meio) e segundo a função de ordenação compare_fields()
 * Entradas: (void**) do array, (int) com os índices inicial e final, (analysisFileds*) dos campos a serem comparados e (dataType) do tipo de arquivo
 * Saída: (int) da posição do pivô
 */
int quick_sort_partition (void** array, int begin, int end, analysisFields* order, dataType type) {
	// Define pivô = meio
	int mid = begin + (end - begin) / 2;
	void* pivot =  array[mid]; 
	array[mid] = array[begin];

    // Define cursores
	int left = begin+1;
	int right = end;
    // Move cursores até achar um elemento errado em cada extremidade
    // Uma vez acha, os troca e procura os pŕoximos até que esteja separado em:
    // Menores que pivô | pivô | maiores que pivô
	while (left <= right) {
        while (left <= end && compare_fields(array[left], pivot, type, order))
			left++;
        while (right > begin && compare_fields(pivot, array[right], type, order))
			right--;
        if (left <= right) {
			void* swap = array[left];
			array[left++] = array[right];
			array[right--] = swap;
        }
    }

    // Reordena últimos valores e retorna posição do pivô
	array[begin] = array[right];
	array[right] = pivot;
	return right;
}
