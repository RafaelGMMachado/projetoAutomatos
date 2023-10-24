# projetoAutomatos
Cria um autômato determinístico finito que, dada uma palavra w ∈ {a, b} ∗, reconhece a linguagem {v ∈ {a, b} ∗ : w ´e subpalavra de v}.

Regras

• Na˜o ´e permitida a reutiliza¸ca˜o de nenhum co´digo. Comece seu co´digo do zero.

• O programa deve ser implementado individualmente.

• Linguagens permitidas: C ou C++.

• Entregue o c´odigo-fonte em um u´nico arquivo (EP1.c ou EP1.cpp), via Moodle.

• Seu programa ser´a compilado num sistema linux com um dos comandos a seguir.

gcc -ansi EP1.c

g++ -ansi EP1.cpp

Portanto, vocˆe deve utilisar os padr˜oes ANSI C (C90) ou C++ 98.

• O script de teste vai rodar seu programa, por exemplo, com uma das linhas a seguir:

java EP1 < in001.txt > out001.txt

a.out < in001.txt > out001.txt

Isso ´e apenas um exemplo pois, como ser˜ao uma centena de testes, os nomes dos

´

arquivos de entrada e sa´ıda ir˜ao variar. N˜ao leia a entrada de um arquivo!!! E

imprescind´ıvel que vocˆe leia a entrada da entrada-padra˜o e escreva na sa´ıda-padra˜o<sup>1</sup>.

• Seu programa deve seguir rigorosamente as especiﬁcac¸o˜es de entrada e a sa´ıda, pois

a nota deste projeto ser´a atribuida por um script que faz testes automatizados no

programa submetido. O script de teste sera´ disponibilizado no Moodle.

Enunciado

Dada uma palavra w ∈ {a, b}∗, vocˆe dever´a implementar um DFA<sup>2</sup> que reconhece a

linguagem {v ∈ {a, b} : w ´e subpalavra de v .

∗

}

Exemplo: para w = abab, o DFA na Figura 1 reconhece as palavras que tˆem abab como

subpalavra.

<sup>1</sup>Se vocˆe n˜ao sabe o que ´e entrada-padr˜ao ou sa´ıda-padr˜ao, n˜ao tente adivinhar: pesquise no Google!

<sup>2</sup>D FA ´e uma abreviac¸˜ao de um termo em inglˆes: deterministic ﬁnite automaton.

1



<a name="br2"></a> 

b

a

a

b

a

b

ε

a

ab

a

aba

abab

a,b

b

Figura 1: DFA para abab

1 Descri¸c˜ao geral do DFA

Dadas palavras w, u ∈ {a, b} , dizemos que u ´e um preﬁxo de w se existe v

∗

∈ {

a, b tal

}∗

que w = uv. Para todo w ∈ {a, b} , seja (w) o conjunto de todos os preﬁxos de w. Note

∗

P

que ε e w sa˜o sempre preﬁxos de w (i.e., sempre vale que {w, ε} ⊆ P(w)).

Dadas palavras w, v ∈ {a, b} , dizemos que v ´e um suﬁxo de w se w = uv para alguma

∗

palavra u ∈ {a, b} . Para todo w

∗

∈ {

a, b , seja (w) o conjunto de todos os suﬁxos de w.

}∗

S

Note tamb´em que {w, ε} ⊆ S(w).

Para w ∈ {a, b} , seja A(w) = (Q, Σ, δ, s, F) o DFA deﬁnido por:

∗

• Q = P(w),

• Σ = {a, b},

• s = ε,

• F = {w}, e

• func¸a˜o de transic¸a˜o: para v ∈ Q e σ ∈ Σ, deﬁna δ(v, σ) = s tal que s ´e uma palavra

no conjunto S(vσ) ∩ P(w) de maior comprimento poss´ıvel.

2 Especiﬁ¸c˜ao de entrada e sa´ıda

Entrada: A entrada deve ser lida da entrada-padra˜o. A primeira linha da entrada ´e uma

palavra w ∈ {a, b} de comprimento pelo menos 1 e no m´aximo 10.

∗

A segunda linha ´e um inteiro positivo k ≤ 1000. As k linhas seguintes consistem de

exatamente uma palavra v ∈ {a, b}∗ (seguida de quebra-de-linha) de comprimento pelo

menos 1 e no m´aximo 200. Sejam v , . . . , v as k palavras dessas linhas (em ordem).

1

k

Exemplo de entrada:

abab

4

ab

abababab

baaabbbba

a

2



<a name="br3"></a> 

Isto ´e, w = abab, k = 4, v = ab, v = abababab, v = baaabbbba, v = a.

1

2

3

4

C´odigo: O seu c´odigo deve implementar o D FA A(w). Para cada palavra v<sub>i</sub>, vocˆe deve

processar v percorrendo os estados do autˆomato e decidir se v ´e aceita. Aten¸c˜ao:

i

i

Crie uma fun¸c˜ao com nome constroi que deve construir A(w) e uma fun¸c˜ao

chamada percorre que deve percorrer os estados do autoˆmato dada uma palavra

(naturalmente, estas fun¸co˜es podem fazer chamadas para outras fun¸co˜es).

Sa´ıda: A sa´ıda deve ser escrita na sa´ıda-padr˜ao. Vocˆe deve come¸car imprimindo |w| + 1

linhas seguidas de k linhas no seguinte formato.

Na i-´esima linha vocˆe deve imprimir o preﬁxo p de w de comprimento i − 1 seguido

do estado δ(p, a) e do estado δ(p, b). Separe as palavras por exatamente um espa¸co em

branco (sem espa¸co depois da u´ltima palavra). Use eps para denotar ε.

Para i ∈ {1, . . . , k}, a (|w| + 1 + i)-´esima linha deve conter exatamente um nu´mero: 1

se w ´e subpalavra de v e 0 caso contra´rio.

i

Exemplo de sa´ıda:

eps a eps

a a ab

ab aba eps

aba a abab

abab abab abab

0

1

0

0

3


