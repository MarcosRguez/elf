/**
 * @file utilidades.ixx
 * @author MarcosRguez (alu0101470368@ull.edu.es)
 * @brief
 * @version 0.1
 * @date 02/05/2024
 *
 *
 */
module;
#include <cassert>
export module utils;
import std;
using namespace std::literals;
export {
template <typename T, template <typename...> typename D>
struct is_specialization : std::false_type {};
template <template <typename...> typename T, typename... D>
struct is_specialization<T<D...>, T> : std::true_type {};
template <typename T, template <typename...> typename D>
constexpr auto is_specialization_v{is_specialization<T, D>::value};
/**
 * @brief Carga un fichero
 * @tparam T std::string o std::vector
 * @param ruta ruta al fichero
 * @return Datos del fichero en la estructura del parámetro de plantilla
 */
template <typename T>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
auto CargarFichero(
	const
#if __cpp_lib_filesystem >= 201703l
	std::filesystem::path
#else
	std::string
#endif
		& ruta) -> T {
#if __cpp_lib_logical_traits >= 201510l
	static_assert(std::disjunction_v<std::is_same<T, std::string>, is_specialization<T, std::vector>>);
#endif
	T resultado;
	std::fstream file{ruta};
	if (!file.is_open()) { throw std::runtime_error{"Fichero no encontrado"}; }
	auto fsize{file.tellg()};
	file.seekg(0, std::fstream::end);
	resultado.resize(fsize = file.tellg() - fsize);
	file.seekg(std::fstream::beg);
	file.read(
		reinterpret_cast<char*>(
#if __cplusplus >= 201703l
			resultado.data()
#else
			const_cast<char*>(resultado.data())
#endif
				),
		fsize);
	return resultado;
}
template <typename T, std::size_t N>
constexpr auto contains(const std::array<T, N>& contenedor, const T& valor) noexcept -> bool {
	return
#if __cpp_lib_ranges >= 201911l
		std::ranges::find(contenedor, valor)
#else
		std::find(contenedor.cbegin(), contenedor.cend(), valor)
#endif
		!= contenedor.cend();
}
template <typename T>
constexpr auto contains(const std::vector<T>& contenedor, const T& valor) noexcept -> bool {
	return
#if __cpp_lib_ranges >= 201911l
		std::ranges::find(contenedor, valor)
#else
		std::find(contenedor.cbegin(), contenedor.cend(), valor)
#endif
		!= contenedor.cend();
}
template <typename T>
constexpr auto contains(const std::deque<T>& contenedor, const T& valor) noexcept -> bool {
	return
#if __cpp_lib_ranges >= 201911l
		std::ranges::find(contenedor, valor)
#else
		std::find(contenedor.cbegin(), contenedor.cend(), valor)
#endif
		!= contenedor.cend();
}
template <typename T>
constexpr auto contains(const std::forward_list<T>& contenedor, const T& valor) noexcept -> bool {
	return
#if __cpp_lib_ranges >= 201911l
		std::ranges::find(contenedor, valor)
#else
		std::find(contenedor.cbegin(), contenedor.cend(), valor)
#endif
		!= contenedor.cend();
}
template <typename T>
constexpr auto contains(const std::list<T>& contenedor, const T& valor) noexcept -> bool {
	return
#if __cpp_lib_ranges >= 201911l
		std::ranges::find(contenedor, valor)
#else
		std::find(contenedor.cbegin(), contenedor.cend(), valor)
#endif
		!= contenedor.cend();
}
template <typename T, std::size_t N>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto size_bytes(const std::array<T, N>&) noexcept -> std::size_t;
template <typename T>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto size_bytes(const std::vector<T>&) noexcept -> std::size_t;
#if __cpp_lib_inplace_vector >= 202406l
template <typename T, std::size_t N>
	#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
	#endif
constexpr auto size_bytes(const std::inplace_vector<T, N>&) noexcept -> std::size_t;
#endif
template <typename T>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto size_bytes(const std::deque<T>&) noexcept -> std::size_t;
template <typename T>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto size_bytes(const std::forward_list<T>&) noexcept -> std::size_t;
template <typename T>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto size_bytes(const std::list<T>&) noexcept -> std::size_t;
#if __cplusplus >= 202002l
template <typename L, typename R>
	#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
	#endif
constexpr auto operator<=>(const std::reference_wrapper<L>& lhs, const std::reference_wrapper<R>& rhs) {
	return lhs.get() <=> rhs.get();
}
#endif
template <typename T>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto unmove(T&& t) noexcept -> T& {
	return static_cast<T&>(t);
}
template <typename... T>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
auto VecToVar(const std::vector<std::variant<T...>>& vec) -> std::variant<std::vector<T>...> {
	std::variant<std::vector<T>...> resultado;
	for (const auto& i : vec) {
		i.visit([&](const auto& value) {
			std::get<std::vector<std::remove_cvref_t<decltype(value)>>>(resultado).push_back(value);
		});
	}
	return resultado;
}
template <typename... T>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
auto VarToVec(const std::variant<std::vector<T>...>& var) -> std::vector<std::variant<T...>> {
	std::vector<std::variant<T...>> resultado;
	var.visit([&](const auto& vec) {
		for (const auto& i : vec) {
			resultado.push_back(i);
		}
	});
	return resultado;
}
template <typename K, typename V>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto values(const std::unordered_map<K, V>& m) -> std::vector<V> {
	std::vector<V> resultado;
	resultado.reserve(m.size());
	for (const auto& [_, v] : m) {
		resultado.push_back(v);
	}
	return resultado;
}
template <typename T>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto starts_with(const std::vector<T>& c, const std::vector<T>& prefijo) -> bool {
	if (prefijo.size() > c.size()) { return false; }
	for (auto i{0uz}; i < prefijo.size(); i++) {
		if (c[i] != prefijo[i]) { return false; }
	}
	return true;
}
template <typename T, std::size_t EXTENT>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto single(const std::span<const T, EXTENT>& c) -> T {
	if (c.size() != 1uz) {
		throw std::runtime_error{"mal"};
	}
	return c.front();
}
template <typename T, std::size_t N>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto single(const std::array<T, N>& c) -> T {
	if (c.size() != 1uz) {
		throw std::runtime_error{"mal"};
	}
	return c.front();
}
template <typename T>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto single(const std::vector<T>& c) -> T {
	if (c.size() != 1uz) {
		throw std::runtime_error{"mal"};
	}
	return c.front();
}
template <typename T, std::size_t N>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto single(const std::inplace_vector<T, N>& c) -> T {
	if (c.size() != 1uz) {
		throw std::runtime_error{"mal"};
	}
	return c.front();
}
template <typename T>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto single(const std::deque<T>& c) -> T {
	if (c.size() != 1uz) {
		throw std::runtime_error{"mal"};
	}
	return c.front();
}
template <typename T>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
auto PrefijoComún(const std::unordered_set<std::vector<T>>& cadenas) -> std::vector<T> {
	if (cadenas.empty()) { return {}; }
	std::vector<T> resultado;
	for (auto i{cadenas.begin()}; i != cadenas.cend(); i++) {
		for (auto j{std::next(i)}; j != cadenas.cend(); j++) {
			auto prefijo{[]<typename U>(const std::vector<U>& a, const std::vector<U>& b) -> std::vector<U> {
				std::vector<U> resultado;
				for (auto i{0uz}; i < std::min(a.size(), b.size()); i++) {
					if (a[i] != b[i]) { break; }
					resultado.push_back(a[i]);
				}
				return resultado;
			}(*i, *j)};
			if (prefijo.size() > resultado.size()) { resultado = std::move(prefijo); }
		}
	}
	return resultado;
}
template <typename... U, typename... T>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto VariantConv(const std::variant<T...>& cosa, const std::variant<U...>&& = {}) -> std::variant<U...> {
	return cosa.visit([](const auto& val) -> std::variant<U...> {
		if constexpr (std::disjunction_v<std::is_same<std::decay_t<decltype(val)>, U>...>) {
			return std::variant<U...>{val};
		} else {
			throw std::bad_variant_access{};
		}
	});
}
template <class T>
struct remove_monostate;
template <class... Ts>
struct remove_monostate<std::variant<Ts...>> {
	template <class T>
	struct keep : std::bool_constant<!std::same_as<T, std::monostate>> {};
	using type = decltype([]<class... Us>(
													std::type_identity<Us>...) -> std::variant<Us...> {
		return {};
	}(
																											 std::conditional_t<
																												 keep<Ts>::value,
																												 std::type_identity<Ts>,
																												 std::type_identity<void>>{}...));
};
template <typename... U, typename... T>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto VariantConv(const std::unordered_set<std::variant<T...>>& cosa, const std::variant<U...>&& = {}) -> std::unordered_set<std::variant<U...>> {
	std::unordered_set<std::variant<U...>> res;
	for (const auto& v : cosa) {
		res.insert(VariantConv<U...>(v));
	}
	return res;
}
template <typename... U, typename... T>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto VariantConv(const std::vector<std::variant<T...>>& cosa, const std::variant<U...>&& = {}) -> std::vector<std::variant<U...>> {
	std::vector<std::variant<U...>> res;
	for (const auto& v : cosa) {
		res.push_back(VariantConv<U...>(v));
	}
	return res;
}
template <typename... U, typename V, std::size_t EXTENT>
requires(EXTENT == std::dynamic_extent && is_specialization_v<std::remove_cvref_t<V>, std::variant>)
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto VariantConv(const std::span<V, EXTENT>& cosa, const std::variant<U...>&& = {}) -> std::vector<std::variant<U...>> {
	std::vector<std::variant<U...>> res;
	res.reserve(cosa.size());
	for (const auto& v : cosa) {
		res.push_back(VariantConv<U...>(v));
	}
	return res;
}
template <typename... U, typename V, std::size_t EXTENT>
requires(EXTENT != std::dynamic_extent && is_specialization_v<std::remove_cvref_t<V>, std::variant>)
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto VariantConv(const std::span<V, EXTENT>& cosa, const std::variant<U...>&& = {}) -> std::array<std::variant<U...>, EXTENT> {
	std::array<std::variant<U...>, EXTENT> res;
	for (auto i{0uz}; i < cosa.size(); i++) {
		res[i] = VariantConv<U...>(cosa[i]);
	}
	return res;
}
template <std::size_t N, typename... U, typename... T>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto VariantConv(const std::inplace_vector<std::variant<T...>, N>& cosa, const std::variant<U...>&& = {}) -> std::inplace_vector<std::variant<U...>, N> {
	std::inplace_vector<std::variant<U...>, N> res;
	for (const auto& v : cosa) {
		res.push_back(VariantConv<U...>(v));
	}
	return res;
}
template <typename... U, typename... T>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto VariantConv(const std::unordered_set<std::vector<std::variant<T...>>>& cosa, const std::variant<U...>&& = {}) -> std::unordered_set<std::vector<std::variant<U...>>> {
	std::unordered_set<std::vector<std::variant<U...>>> res;
	for (const auto& v : cosa) {
		res.insert(VariantConv<U...>(v));
	}
	return res;
}
template <typename... U, typename... T>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto variantCast(const std::initializer_list<T...> cosa, const std::variant<U...>&& = {}) -> std::initializer_list<std::variant<U...>> {
}
/**
 * @brief Sólo funciona si U es subconjunto de T
 *
 * @tparam ...T
 * @param cosa
 * @param
 * @return
 */
template <typename... U, typename... T>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto VariantConvBotar(const std::unordered_set<std::vector<std::variant<T...>>>& cosa, const std::variant<U...>&& = {}) -> std::unordered_set<std::vector<std::variant<U...>>> {
	std::unordered_set<std::vector<std::variant<U...>>> res;
	for (const auto& v : cosa) {
		std::vector<std::variant<U...>> temp;
		for (const auto& i : v) {
			if ((std::holds_alternative<U>(i) || ...)) {
				temp.push_back(VariantConv<U...>(i));
			}
		}
		res.insert(temp);
	}
	return res;
}
template <typename... U, typename... T, std::size_t K>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto VariantConvBotar(const std::unordered_set<std::inplace_vector<std::variant<T...>, K>>& cosa, const std::variant<U...>&& = {}) -> std::unordered_set<std::inplace_vector<std::variant<U...>, K>> {
	std::unordered_set<std::inplace_vector<std::variant<U...>, K>> res;
	for (const auto& v : cosa) {
		std::inplace_vector<std::variant<U...>, K> temp;
		for (const auto& i : v) {
			if ((std::holds_alternative<U>(i) || ...)) {
				temp.push_back(VariantConv<U...>(i));
			}
		}
		res.insert(temp);
	}
	return res;
}
template <typename... U, typename T, std::size_t K>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto envariar(const std::unordered_set<std::inplace_vector<T, K>>& cosa, const std::variant<U...>&& = {}) -> std::unordered_set<std::inplace_vector<std::variant<U...>, K>> {
	std::unordered_set<std::inplace_vector<std::variant<U...>, K>> res;
	for (const auto& v : cosa) {
		std::inplace_vector<std::variant<U...>, K> temp;
		for (const auto& i : v) {
			// if ((std::holds_alternative<U>(i) || ...)) {
			// 	temp.push_back(VariantConv<U...>(i));
			// }
			temp.push_back(std::variant<U...>{i});
		}
		res.insert(temp);
	}
	return res;
}
template <typename K, typename... U, typename... T>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto VariantConv(const std::unordered_map<K, std::unordered_set<std::vector<std::variant<T...>>>>& cosa, const std::variant<U...>&& = {}) -> std::unordered_map<K, std::unordered_set<std::vector<std::variant<U...>>>> {
	std::unordered_map<K, std::unordered_set<std::vector<std::variant<U...>>>> res;
	for (const auto& v : cosa) {
		// res.insert(VariantConv<U...>(v));
		res.emplace(v.first, VariantConv<U...>(v.second));
	}
	return res;
}
template <typename T>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto Unión(const std::unordered_set<T>& lhs, const std::unordered_set<T>& rhs) -> std::unordered_set<T> {
	std::unordered_set<T> resultado;
	for (const auto& i : lhs) {
		resultado.insert(i);
	}
	for (const auto& i : rhs) {
		resultado.insert(i);
	}
	return resultado;
}
template <typename T>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto Intersección(const std::unordered_set<T>& lhs, const std::unordered_set<T>& rhs) -> std::unordered_set<T> {
	std::unordered_set<T> resultado;
	for (const auto& i : lhs) {
		if (rhs.contains(i)) { resultado.insert(i); }
	}
	return resultado;
}
template <typename T>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto Diferencia(const std::unordered_set<T>& lhs, const std::unordered_set<T>& rhs) -> std::unordered_set<T> {
	std::unordered_set<T> resultado;
	for (const auto& i : lhs) {
		if (!rhs.contains(i)) { resultado.insert(i); }
	}
	return resultado;
}
template <typename T>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto Diferencia(const std::set<T>& lhs, const std::set<T>& rhs) -> std::set<T> {
	std::set<T> resultado;
	for (const auto& i : lhs) {
		if (!rhs.contains(i)) { resultado.insert(i); }
	}
	return resultado;
}
template <typename T>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto DiferenciaSimétrica(const std::unordered_set<T>& lhs, const std::unordered_set<T>& rhs) -> std::unordered_set<T> {
	return Diferencia(Unión(lhs, rhs), Intersección(lhs, rhs));
}
template <typename T, typename F>
auto extract_insert(std::unordered_set<T>& conjunto, typename std::unordered_set<T>::const_iterator position, F&& f) -> decltype(auto) {
	auto nodo{conjunto.extract(position)};
	// assert(nodo);
	std::forward<F>(f)(nodo.value());
	return conjunto.insert(position, std::move(nodo));
}
template <typename T, typename F>
auto extract_insert(std::unordered_set<T>& conjunto, const typename std::unordered_set<T>::key_type& k, F&& f) -> decltype(auto) {
	auto nodo{conjunto.extract(k)};
	// assert(nodo);
	std::forward<F>(f)(nodo.value());
	return conjunto.insert(std::move(nodo));
}
auto Convertir(const std::u32string& str) -> std::wstring {
	return std::wstring{reinterpret_cast<const wchar_t*>(str.data()), (str.size() * sizeof(char32_t)) / sizeof(wchar_t)};
}
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto plasmarControl(const char& c) -> std::string {
	switch (c) {
		case '\x00': return "␀"s;
		case '\x01': return "␁"s;
		case '\x02': return "␂"s;
		case '\x03': return "␃"s;
		case '\x04': return "␄"s;
		case '\x05': return "␅"s;
		case '\x06': return "␆"s;
		case '\a': return "␇"s;
		case '\b': return "␈"s;
		case '\t': return "␉"s;
		case '\n': return "␊"s;
		case '\v': return "␋"s;
		case '\f': return "␌"s;
		case '\r': return "␍"s;
		case '\x0E': return "␎"s;
		case '\x0F': return "␏"s;
		case '\x1F': return "␟"s;
		case ' ': return "␠"s;
		case '\x7F': return "␡"s;
		default: return std::string{&c, 1uz};
	}
}
template <typename D, typename T, std::size_t EXTENT>
requires(EXTENT != std::dynamic_extent)
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto to_single(const std::span<const T, EXTENT>& in) -> D {
	static_assert(sizeof(T) * EXTENT == sizeof(D));
	return std::span{reinterpret_cast<const D*>(in.data()), in.size()}.at(0);
}
template <typename D, typename T, std::size_t EXTENT>
requires(EXTENT == std::dynamic_extent)
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto to_single(const std::span<const T, EXTENT>& in) -> D {
	assert(sizeof(T) * in.size() == sizeof(D));
	return std::span{reinterpret_cast<const D*>(in.data()), in.size()}.at(0);
}
template <typename D, typename T, std::size_t EXTENT>
requires(EXTENT != std::dynamic_extent)
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto to_array(const std::span<const T, EXTENT>& in) -> std::array<D, EXTENT> {
	std::array<D, EXTENT> resultado;
	for (auto i{0uz}; i < EXTENT; i++) {
		resultado[i] = *(reinterpret_cast<const D*>(in.data()) + i);
	}
	return resultado;
}
template <std::size_t N, typename T>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto to_array(const std::basic_string_view<T>& in) -> std::array<T, N> {
	std::array<T, N> resultado;
	if (N != in.size()) {
		throw std::length_error{""};
	}
	for (auto i{0uz}; i < N; i++) {
		resultado[i] = in[i];
	}
	return resultado;
}
template <typename D, typename T, std::size_t EXTENT>
requires(EXTENT != std::dynamic_extent)
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto to_vector(const std::span<const T, EXTENT>& in) -> std::vector<D> {
	std::vector<D> resultado;
	resultado.resize(EXTENT);
	for (auto i{0uz}; i < EXTENT; i++) {
		resultado[i] = *(reinterpret_cast<const D*>(in.data()) + i);
	}
	return resultado;
}
template <typename D, typename T, std::size_t EXTENT>
requires(EXTENT == std::dynamic_extent)
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto to_vector(const std::span<const T, EXTENT>& in) -> std::vector<D> {
	std::vector<D> resultado;
	resultado.resize(in.size_bytes() / sizeof(D));
	for (auto i{0uz}; i < in.size_bytes() / sizeof(D); i++) {
		resultado[i] = *(reinterpret_cast<const D*>(in.data()) + i);
	}
	return resultado;
}
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto repetir(const std::string_view& sv, const std::size_t& n) -> std::string {
	std::string resultado;
	resultado.reserve(sv.size() * n);
	for (auto i{0uz}; i < n; ++i) {
		resultado += sv;
	}
	return resultado;
}
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto contarCaracteres(std::string_view s) -> std::size_t {
	std::size_t resultado{};
	for (auto c : s) {
		if ((static_cast<unsigned char>(c) & 0xC0) != 0x80) {
			++resultado;
		}
	}
	return resultado;
}
template <typename C>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto caseInsensitiveEqual(const std::basic_string_view<C>& lhs, const std::basic_string_view<C>& rhs) -> bool {
	if (lhs.size() != rhs.size()) {
		return false;
	}
	for (auto i{0uz}; i < lhs.size(); ++i) {
		if (std::tolower(lhs[i], std::locale::classic()) != std::tolower(rhs[i], std::locale::classic())) {
			return false;
		}
	}
	return true;
}
template <typename T>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto tarjan(const std::unordered_map<T, std::unordered_set<T>>& dependencias) -> std::vector<std::vector<T>> {
	std::vector<std::vector<T>> resultado;
	std::stack<T> pila;
	std::unordered_set<T> enPila;
	std::unordered_set<T> sinVisitar;
	std::unordered_set<T> visitados;
	std::unordered_map<T, std::size_t> indexs;
	std::unordered_map<T, std::size_t> lowlinks;
	auto index{0uz};
	for (const auto& [k, v] : dependencias) {
		sinVisitar.insert(k);
		sinVisitar.insert_range(v);
	}
	for (const auto& i : sinVisitar) {
		[&](this auto&& self, const T& nodo) -> void {
			if (!enPila.contains(nodo) && !visitados.contains(nodo)) {
				visitados.insert(nodo);
				pila.push(nodo);
				enPila.insert(nodo);
				indexs.emplace(nodo, index);
				lowlinks.emplace(nodo, index);
				index++;
				if (dependencias.contains(nodo)) {
					for (const auto& j : dependencias.at(nodo)) {
						self(j);
						if (enPila.contains(j)) {
							lowlinks[nodo] = std::min(lowlinks.at(nodo), lowlinks.at(j));
						}
					}
				}
				if (lowlinks.at(nodo) == indexs.at(nodo)) {
					std::vector<T> componente;
					assert(!pila.empty());
					while (pila.top() != nodo) {
						if (lowlinks.at(pila.top()) == lowlinks.at(nodo)) {
							componente.push_back(pila.top());
						}
						enPila.erase(pila.top());
						pila.pop();
					}
					componente.push_back(pila.top());
					enPila.erase(pila.top());
					pila.pop();
					resultado.push_back(componente);
				}
			}
		}(i);
		enPila.clear();
		while (!pila.empty()) { pila.pop(); }
	}
	// descartar
	std::vector<std::vector<T>> copia;
	for (auto i{0uz}; i < resultado.size(); i++) {
		if (resultado[i].size() == 1uz) {
			if (!dependencias.contains(resultado[i].front())) {
				continue;
			} else if (!dependencias.at(resultado[i].front()).contains(resultado[i].front())) {
				continue;
			} else {
				copia.push_back(resultado[i]);
			}
		} else {
			copia.push_back(resultado[i]);
		}
	}
	return copia;
}
template <typename T, std::size_t K>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto concatenaciónTruncada(
	const std::unordered_set<std::inplace_vector<T, K>>& lhs,
	const std::unordered_set<std::inplace_vector<T, K>>& rhs) -> std::unordered_set<std::inplace_vector<T, K>> {
	std::unordered_set<std::inplace_vector<T, K>> resultado;
	for (const auto& i : lhs) {
		if (i.size() < K) {
			for (const auto& j : rhs) {
				std::inplace_vector<T, K> cosa{i};
				cosa.reserve(K);
				for (const auto& a : i) {
					if (cosa.size() == K) {
						break;
					}
					cosa.push_back(a);
				}
				for (const auto& a : j) {
					if (cosa.size() == K) {
						break;
					}
					cosa.push_back(a);
				}
				assert(cosa.size() <= K);
				resultado.insert(cosa);
			}
		} else if (i.size() == K) {
			resultado.insert(i);
		} else {
			throw "inesperado";
		}
	}
	return resultado;
}
template <typename T>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto concatenaciónTruncada(
	const std::unordered_set<std::vector<T>>& lhs,
	const std::unordered_set<std::vector<T>>& rhs,
	std::size_t k) -> std::unordered_set<std::vector<T>> {
	std::unordered_set<std::vector<T>> resultado;
	for (const auto& i : lhs) {
		if (i.size() < k) {
			for (const auto& j : rhs) {
				std::vector<T> cosa{i};
				cosa.reserve(k);
				for (const auto& a : i) {
					if (cosa.size() == k) {
						break;
					}
					cosa.push_back(a);
				}
				for (const auto& a : j) {
					if (cosa.size() == k) {
						break;
					}
					cosa.push_back(a);
				}
				assert(cosa.size() <= k);
				resultado.insert(cosa);
			}
		} else if (i.size() == k) {
			resultado.insert(i);
		} else {
			throw "inesperado";
		}
	}
	return resultado;
}
// template <typename T>
// constexpr auto kahn(
// 	const std::ranges::range auto& r,
// 	const std::unordered_map<T, std::unordered_set<T>>& antidependencias,
// 	const std::invocable auto& f) -> std::vector<T> {
// 	std::vector<T> resultado;
// 	return resultado;
// }
} // namespace utils
template <typename T>
struct std::hash<std::vector<T>> {
#if __has_cpp_attribute(nodiscard)
	[[nodiscard]]
#endif
	constexpr auto operator()(const std::vector<T>& v) const noexcept -> std::size_t {
		return std::ranges::fold_left(v, 0uz, [](const auto& lhs, const auto& rhs) noexcept { return lhs ^ std::hash<T>{}(rhs); });
	}
};
template <typename T>
struct std::hash<std::unordered_set<T>> {
#if __has_cpp_attribute(nodiscard)
	[[nodiscard]]
#endif
	constexpr auto operator()(const std::unordered_set<T>& v) const noexcept -> std::size_t {
		return std::ranges::fold_left(v, 0uz, [](const auto& lhs, const auto& rhs) noexcept { return lhs ^ std::hash<T>{}(rhs); });
	}
};
template <typename T, std::size_t N>
struct std::hash<std::array<T, N>> {
#if __has_cpp_attribute(nodiscard)
	[[nodiscard]]
#endif
	constexpr auto operator()(const std::array<T, N>& v) const noexcept -> std::size_t {
		return std::ranges::fold_left(v, 0uz, [](const auto& lhs, const auto& rhs) noexcept { return lhs ^ std::hash<T>{}(rhs); });
	}
};
template <typename T, std::size_t N>
struct std::hash<std::inplace_vector<T, N>> {
#if __has_cpp_attribute(nodiscard)
	[[nodiscard]]
#endif
	constexpr auto operator()(const std::inplace_vector<T, N>& v) const noexcept -> std::size_t {
		return std::ranges::fold_left(v, 0uz, [](const auto& lhs, const auto& rhs) noexcept { return lhs ^ std::hash<T>{}(rhs); });
	}
};
template <typename T1, typename T2>
struct std::hash<std::pair<T1, T2>> {
#if __has_cpp_attribute(nodiscard)
	[[nodiscard]]
#endif
	constexpr auto operator()(const std::pair<T1, T2>& p) const noexcept -> std::size_t {
		return std::hash<std::remove_cvref_t<decltype(p.first)>>{}(p.first) ^ std::hash<std::remove_cvref_t<decltype(p.second)>>{}(p.second);
	}
};
template <typename K, typename V>
struct std::hash<std::unordered_map<K, V>> {
#if __has_cpp_attribute(nodiscard)
	[[nodiscard]]
#endif
	constexpr auto operator()(const std::unordered_map<K, V>& v) const noexcept -> std::size_t {
		return std::ranges::fold_left(v, 0uz, [](const auto& lhs, const auto& rhs) noexcept { return lhs ^ std::hash<std::remove_cvref_t<decltype(rhs)>>{}(rhs); });
	}
};
template <typename K, typename V>
struct std::hash<std::map<K, V>> {
#if __has_cpp_attribute(nodiscard)
	[[nodiscard]]
#endif
	constexpr auto operator()(const std::map<K, V>& v) const noexcept -> std::size_t {
		return std::ranges::fold_left(v, 0uz, [](const auto& lhs, const auto& rhs) noexcept { return lhs ^ std::hash<std::remove_cvref_t<decltype(rhs)>>{}(rhs); });
	}
};
template <typename T>
struct std::hash<std::reference_wrapper<T>> {
#if __has_cpp_attribute(nodiscard)
	[[nodiscard]]
#endif
	constexpr auto operator()(const std::reference_wrapper<T>& p) const noexcept -> std::size_t {
		return std::hash<std::remove_cvref_t<T>>{}(p.get());
	}
};
template <typename... T>
struct std::hash<std::tuple<T...>> {
#if __has_cpp_attribute(nodiscard)
	[[nodiscard]]
#endif
	constexpr auto operator()(const std::tuple<T...>& p) const noexcept -> std::size_t {
		return std::apply(
			[]<typename... U>(const U&... u) constexpr noexcept {
				return (std::hash<std::remove_cvref_t<U>>{}(u) ^ ...);
			},
			p);
	}
};