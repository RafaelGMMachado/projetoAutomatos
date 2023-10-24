# Projeto de Autômatos
Cria um autômato determinístico finito que, dada uma palavra w ∈ {a, b} ∗, reconhece a linguagem {v ∈ {a, b} ∗ : w é subpalavra de v}.

# Regras

* Não é permitida a reutilização de nenhum código. Comece seu código do zero.

* O programa deve ser implementado individualmente.

* Linguagens permitidas: C ou C++.

* Entregue o código-fonte em um único arquivo (EP1.c ou EP1.cpp), via Moodle.

&nbsp;

* Seu programa será compilado num sistema linux com um dos comandos a seguir.

    gcc -ansi EP1.c
    g++ -ansi EP1.cpp
Portanto, você deve utilisar os padrões ANSI C (C90) ou C++ 98.

&nbsp;

* O script de teste vai rodar seu programa, por exemplo, com uma das linhas a seguir:

    java EP1 < in001.txt > out001.txt
    a.out < in001.txt > out001.txt

Isso é apenas um exemplo pois, como serão uma centena de testes, os nomes dos arquivos de entrada e saída irão variar. Não leia a entrada de um arquivo!!! É imprescindível que você leia a entrada da entrada-padrao e escreva na saída-padrao<sup>1</sup>.

&nbsp;

* Seu programa deve seguir rigorosamente as especiﬁcações de entrada e a saída, pois a nota deste projeto será atribuida por um script que faz testes automatizados no programa submetido. O script de teste será disponibilizado no Moodle.

&nbsp;

# Enunciado

Dada uma palavra w ∈ {a, b}∗, você deverá implementar um DFA<sup>2</sup> que reconhece a linguagem {v ∈ {a, b} : w é subpalavra de v}.


**Exemplo:** para w = abab, o DFA na Figura 1 reconhece as palavras que têm abab como subpalavra.

&nbsp;

*<sup>1</sup>Se você não sabe o que é entrada-padrão ou saída-padrão, não tente adivinhar: pesquise no Google!*

*<sup>2</sup>D FA é uma abreviação de um termo em inglês: deterministic ﬁnite automaton.*


1
<a name="br2"></a> 
baababεaabaabaababa,bb

Figura 1: DFA para abab

&nbsp;

# 1.  Descrição geral do DFA

Dadas palavras w, u ∈ {a, b}* , dizemos que u é um **preﬁxo** de w se existe v ∈ {a, b} tal que w = uv. Para todo w ∈ {a, b} , seja P(w) o conjunto de todos os preﬁxos de w. Note que ε e w sao sempre preﬁxos de w (i.e., sempre vale que {w, ε} ⊆ P(w)).

Dadas palavras w, v ∈ {a, b}* , dizemos que v é um **suﬁxo** de w se w = uv para alguma palavra u ∈ {a, b} . Para todo w ∈ {a, b}* , seja S(w) o conjunto de todos os suﬁxos de w. Note também que {w, ε} ⊆ S(w).

Para w ∈ {a, b} , seja A(w) = (Q, Σ, δ, s, F) o DFA deﬁnido por:

* Q = P(w),

* Σ = {a, b},

* s = ε,

* F = {w}, e

* funçao de transiçao: para v ∈ Q e σ ∈ Σ, deﬁna δ(v, σ) = s tal que s é uma palavra no conjunto S(vσ) ∩ P(w) de **maior** comprimento possível.

# 2.  Especiﬁção de entrada e saída

**Entrada:** A entrada deve ser lida da entrada-padrao. A primeira linha da entrada é uma palavra w ∈ {a, b}* de comprimento pelo menos 1 e no máximo 10.

A segunda linha é um inteiro positivo k ≤ 1000. As k linhas seguintes consistem de exatamente uma palavra v ∈ {a, b}∗ (seguida de quebra-de-linha) de comprimento pelo menos 1 e no máximo 200. Sejam v<sub>1</sub> , . . . , v<sub>k</sub> as k palavras dessas linhas (em ordem).

&nbsp;

**Exemplo de entrada:**

abab

4

ab

abababab

baaabbbba

a

&nbsp;

Isto é, w = abab, k = 4, v<sub>1</sub> = ab, v<sub>2</sub> = abababab, v<sub>3</sub> = baaabbbba, v<sub>4</sub> = a.

&nbsp;

**Código:** O seu código deve implementar o D FA A(w). Para cada palavra v<sub>i</sub>, você deve processar v<sub>i</sub> percorrendo os estados do autômato e decidir se v<sub>i</sub> é aceita. 
**Atenção:** Crie uma função com nome **constroi** que deve construir A(w) e uma função chamada **percorre** que deve percorrer os estados do autômato dada uma palavra (naturalmente, estas funções podem fazer chamadas para outras funções).

&nbsp;

**Saída:** A saída deve ser escrita na saída-padrão. Você deve começar imprimindo |w| + 1 linhas seguidas de k linhas no seguinte formato. Na i-ésima linha você deve imprimir o preﬁxo p de w de comprimento i − 1 seguido do estado δ(p, a) e do estado δ(p, b). Separe as palavras por exatamente um espaço em branco (sem espaço depois da última palavra). Use eps para denotar ε. Para i ∈ {1, . . . , k}, a (|w| + 1 + i)-ésima linha deve conter exatamente um número: 1 se w é subpalavra de v<sub>i</sub> e 0 caso contrário.

&nbsp;

**Exemplo de saída:**

eps a eps

a a ab

ab aba eps

aba a abab

abab abab abab

0

1

0

0


